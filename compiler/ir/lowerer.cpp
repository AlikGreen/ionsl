#include "lowerer.h"

#include "irStructuredInfo.h"
#include "../ast/declarations.h"
#include "../ast/module.h"
#include "../ast/statements.h"

namespace ionsl
{
    IRModule Lowerer::lower(const Module& input)
    {
        for (const auto decl : input.allDeclarations())
        {
            lowerDecl(*decl);
        }

        return m_builder.module();
    }

    void Lowerer::lowerDecl(const Declaration &decl)
    {
        if (const auto* functionDecl = decl.as<FunctionDecl>())
            lowerFunctionDecl(*functionDecl);
        // else if (const auto* structDecl = decl.as<StructDecl>())
        //     lowerStructDecl(*structDecl);
        else if (const auto* valueDecl = decl.as<ValueDecl>())
            lowerValueDecl(*valueDecl);
        // else if (const auto* enumDecl = decl.as<EnumDecl>())
        //     lowerEnumDecl(*enumDecl);
    }

    void Lowerer::lowerFunctionDecl(const FunctionDecl &decl)
    {
        // FIXME
        if (!decl.body) return;

        std::vector<IRParameter> parameters;
        for (const auto* param : decl.params)
        {
            auto outParam = m_builder.createParameter(param->name, param->type->resolvedType);
            parameters.push_back(outParam);
        }

        m_builder.beginFunction(decl.name, decl.returnType->resolvedType, parameters);

        const BlockId entryBlock = m_builder.createBlock();
        m_builder.setInsertBlock(entryBlock);
        lowerBlockStmt(*decl.body);
        if (!m_builder.currentBlock().terminator)
        {
            m_builder.currentBlock().terminator = IRReturn{};
        }

        m_builder.endFunction(entryBlock);
    }

    PlaceId Lowerer::lowerValueDecl(const ValueDecl &decl)
    {
        const PlaceId place = m_builder.addVariable(decl.name, decl.type->resolvedType);
        m_scopeStack.back().variables[decl.name] = place;
        return place;
    }


    void Lowerer::lowerStmt(const Statement &stmt)
    {
        if(const auto exprStmt = stmt.as<ExprStmt>())
            lowerExpr(*exprStmt->expr);
        else if(const auto declStmt = stmt.as<DeclStmt>())
            lowerDecl(*declStmt->decl);
        else if(const auto blockStmt = stmt.as<BlockStmt>())
            lowerBlockStmt(*blockStmt);
        else if(const auto ifStmt = stmt.as<IfStmt>())
            lowerIfStmt(*ifStmt);
        else if(const auto whileStmt = stmt.as<WhileStmt>())
            lowerWhileStmt(*whileStmt);
        else if(const auto forStmt = stmt.as<ForStmt>())
            lowerForStmt(*forStmt);
        else if(const auto returnStmt = stmt.as<ReturnStmt>())
            lowerReturnStmt(*returnStmt);
        else if(stmt.is<BreakStmt>())
            lowerBreakStmt();
        else if(stmt.is<ContinueStmt>())
            return lowerContinueStmt();
    }

    void Lowerer::lowerIfStmt(const IfStmt &stmt)
    {
        IRConditionalBranch branch;
        branch.condition = lowerExpr(*stmt.condition);

        const BlockId thenBlock = m_builder.createBlock();

        BlockId elseBlock = BlockId::Error;
        const BlockId mergeBlock = m_builder.createBlock();

        if (stmt.elseBranch)
            elseBlock = m_builder.createBlock();
        else
            elseBlock = mergeBlock;

        m_builder.setInsertBlock(thenBlock);
        lowerStmt(*stmt.thenBranch);

        bool thenContinues = !m_builder.currentBlock().terminator.has_value();
        bool elseContinues = true;

        if (stmt.elseBranch)
        {
            m_builder.setInsertBlock(elseBlock);
            lowerStmt(*stmt.elseBranch);
            elseContinues = !m_builder.currentBlock().terminator.has_value();
        }

        if (thenContinues)
        {
            m_builder.setInsertBlock(thenBlock);
            m_builder.currentBlock().terminator = IRBranch{ mergeBlock };
        }

        if (elseBlock != BlockId::Error && elseContinues)
        {
            m_builder.setInsertBlock(elseBlock);
            m_builder.currentBlock().terminator = IRBranch{ mergeBlock };
        }

        if (!thenContinues && !elseContinues)
        {
            m_builder.setInsertBlock(mergeBlock);
            m_builder.currentBlock().terminator = IRUnreachable{};
        }
    }

    void Lowerer::lowerReturnStmt(const ReturnStmt& stmt)
    {
        std::optional<ValueId> value;

        if (stmt.expr)
        {
            value = lowerExpr(*stmt.expr);
        }

        IRReturn irReturn
        {
            .value = value
        };

        m_builder.currentBlock().terminator = irReturn;
    }

    void Lowerer::lowerWhileStmt(const WhileStmt &stmt)
    {
        BlockId exitBlock = m_builder.createBlock();
        BlockId continueBlock = m_builder.createBlock();
        BlockId bodyBlock = m_builder.createBlock();

        const LoopCtx ctx{ continueBlock, exitBlock };
        m_loopStack.push_back(ctx);

        m_builder.setInsertBlock(bodyBlock);
        lowerBlockStmt(*stmt.body);

        m_loopStack.pop_back();

        // todo deal with continues and breaks
        if (!m_builder.currentBlock().terminator)
        {
            m_builder.currentBlock().terminator = IRBranch{ exitBlock };
        }


        m_builder.setInsertBlock(continueBlock);
        ValueId condition = lowerExpr(*stmt.condition);
        m_builder.currentBlock().terminator = IRConditionalBranch{ condition, bodyBlock, exitBlock };

        IRLoopInfo info;
        info.continueBlock = continueBlock;
        info.exitBlock = exitBlock;

        m_builder.setInsertBlock(exitBlock);
    }

    void Lowerer::lowerForStmt(const ForStmt &stmt)
    {
        BlockId exitBlock = m_builder.createBlock();
        BlockId initBlock = m_builder.createBlock();
        BlockId conditionBlock = m_builder.createBlock();
        BlockId continueBlock = m_builder.createBlock(); // increment
        BlockId bodyBlock = m_builder.createBlock();


        m_builder.setInsertBlock(initBlock);
        lowerStmt(*stmt.init);
        m_builder.currentBlock().terminator = IRBranch{ conditionBlock };

        m_builder.setInsertBlock(initBlock);
        const ValueId condition = lowerExpr(*stmt.condition);
        m_builder.currentBlock().terminator = IRConditionalBranch{ condition, bodyBlock, exitBlock };

        m_builder.setInsertBlock(continueBlock);
        lowerExpr(*stmt.increment);
        m_builder.currentBlock().terminator = IRBranch{ conditionBlock };

        const LoopCtx ctx{ continueBlock, exitBlock };
        m_loopStack.push_back(ctx);

        m_builder.setInsertBlock(bodyBlock);
        lowerBlockStmt(*stmt.body);

        m_loopStack.pop_back();

        // TODO deal with continues and breaks
        if (!m_builder.currentBlock().terminator)
        {
            m_builder.currentBlock().terminator = IRBranch{ exitBlock };
        }


        // TODO do something with this
        IRLoopInfo info;
        info.continueBlock = continueBlock;
        info.exitBlock = exitBlock;

        m_builder.setInsertBlock(exitBlock);
    }

    void Lowerer::lowerContinueStmt()
    {
        // TODO use look contexts/scopes to get continue block
        m_builder.currentBlock().terminator = IRBranch{ m_loopStack.back().continueBlock };
    }

    void Lowerer::lowerBreakStmt()
    {
        // TODO use look contexts/scopes to get exit block
        m_builder.currentBlock().terminator = IRBranch{ m_loopStack.back().exitBlock };
    }

    void Lowerer::lowerBlockStmt(const BlockStmt &stmt)
    {
        m_scopeStack.emplace_back();
        for (const auto* statement : stmt.statements)
        {
           lowerStmt(*statement);

            if (m_builder.currentBlock().terminator)
                return; // already terminated
        }
        m_scopeStack.pop_back();
    }

    ValueId Lowerer::lowerExpr(const Expression &expr)
    {
        if(auto* binaryExpr = expr.as<BinaryExpr>())
            return lowerBinaryExpr(*binaryExpr);
        if(auto* unaryExpr = expr.as<UnaryExpr>())
            return lowerUnaryExpr(*unaryExpr);
        if(auto* callExpr = expr.as<CallExpr>())
            return lowerCallExpr(*callExpr);
        if(auto* identifierExpr = expr.as<IdentifierExpr>())
            return lowerIdentifierExpr(*identifierExpr);
        // if(auto* indexExpr = expr.as<IndexExpr>())
        //     return lowerIndexExpr(*indexExpr);
        if(auto* literalExpr = expr.as<LiteralExpr>())
            return lowerLiteralExpr(*literalExpr);
        // if(auto* fieldAccessExpr = expr.as<FieldAccessExpr>())
        //     return lowerFieldAccessExpr(expression, *fieldAccessExpr);
        // if(auto* conversionExpr = expr.as<ConversionExpr>())
        //     return lowerConversionExpr(*conversionExpr);
        // if(auto* constructExpr = expr.as<ConstructExpr>())
        //     return constructExpr->type->resolvedType;

        return ValueId::Error;
    }

    ValueId Lowerer::lowerBinaryExpr(const BinaryExpr &expr)
    {
        if (!isAssignment(expr.op))
        {
            ValueId lhs = lowerExpr(*expr.left);
            ValueId rhs = lowerExpr(*expr.right);
            ValueId result = m_builder.addBinary(lhs, rhs, expr.op);
            return result;
        }

        ValueId value;
        TypeId type;

        if (expr.op != BinaryOp::Assign)
        {
            ValueId lhs = lowerExpr(*expr.left);
            ValueId rhs = lowerExpr(*expr.right);
            value = m_builder.addBinary(lhs, rhs, withoutAssignment(expr.op));

            type = expr.resultType;
        }else
        {
            value = lowerExpr(*expr.right);
            type = expr.right->resultType;
        }


        IRStore store{};
        store.dst = lowerPlace(*expr.left);
        store.value = value;
        store.type = type;

        m_builder.addInstruction(store);
        return store.value;
    }

    ValueId Lowerer::lowerUnaryExpr(const UnaryExpr &expr)
    {
        const ValueId operand = lowerExpr(*expr.operand);
        const ValueId result = m_builder.addUnary(operand, expr.op);

        return result;
    }

    ValueId Lowerer::lowerCallExpr(const CallExpr &expr)
    {
        FunctionId function = m_functions.at(expr.functionDecl);
        std::vector<ValueId> args;

        for (const auto arg : expr.args)
        {
            args.push_back(lowerExpr(*arg));
        }

        return m_builder.addCall(expr.resultType, function, args);
    }

    ValueId Lowerer::lowerLiteralExpr(const LiteralExpr &expr)
    {
        return m_builder.addConstant(expr.resultType, expr.value);
    }

    ValueId Lowerer::lowerIdentifierExpr(const IdentifierExpr &expr)
    {
        auto decl = m_decls.get(expr.decl);

        if (auto valDecl = decl->as<ValueDecl>())
        {
            const PlaceId src = findVar(valDecl->name);
            const TypeId type = valDecl->type->resolvedType;
            return m_builder.addLoad(src, type);
        }

        return ValueId::Error;
    }

    PlaceId Lowerer::lowerPlace(const Expression &expr)
    {
        // if(auto* binaryExpr = expr.as<BinaryExpr>())
        //     return lowerBinaryPlace(*binaryExpr);
        // if(auto* unaryExpr = expr.as<UnaryExpr>())
        //     return lowerUnaryPlace(*unaryExpr);
        // if(auto* callExpr = expr.as<CallExpr>())
        //     return lowerCallPlace(*callExpr);
        if(auto* identifierExpr = expr.as<IdentifierExpr>())
            return lowerIdentifierPlace(*identifierExpr);
        // if(auto* indexExpr = expr.as<IndexExpr>())
        //     return lowerIndexExpr(*indexExpr);
        // if(auto* literalExpr = expr.as<LiteralExpr>())
        //     return lowerLiteralExpr(*literalExpr);
        // if(auto* fieldAccessExpr = expr.as<FieldAccessExpr>())
        //     return lowerFieldAccessExpr(expression, *fieldAccessExpr);
        // if(auto* conversionExpr = expr.as<ConversionExpr>())
        //     return lowerConversionExpr(*conversionExpr);
        // if(auto* constructExpr = expr.as<ConstructExpr>())
        //     return constructExpr->type->resolvedType;

        return PlaceId::Error;
    }

    PlaceId Lowerer::lowerIdentifierPlace(const IdentifierExpr &expr)
    {
        auto decl = m_decls.get(expr.decl);

        if (const auto valDecl = decl->as<ValueDecl>())
        {
            return findVar(valDecl->name);
        }

        return PlaceId::Error;
    }

    PlaceId Lowerer::findVar(const SymbolId name) const
    {
        for (const auto& scope : m_scopeStack)
        {
            if (const auto it = scope.variables.find(name); it != scope.variables.end())
                return it->second;
        }

        return PlaceId::Error;
    }
}
