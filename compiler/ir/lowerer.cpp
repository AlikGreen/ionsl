#include "lowerer.h"

#include "../ast/declarations.h"
#include "../ast/statements.h"

namespace ionsl
{
    IRModule Lowerer::lower(const Module& input)
    {
        IRModule output;

        return output;
    }

    void Lowerer::lowerDecl(const Declaration &decl, LowerContext &ctx)
    {
        if (const auto* functionDecl = decl.as<FunctionDecl>())
            lowerFunctionDecl(*functionDecl, ctx);
        // else if (const auto* structDecl = decl.as<StructDecl>())
        //     lowerStructDecl(*structDecl, ctx);
        else if (const auto* valueDecl = decl.as<ValueDecl>())
        {
            const PlaceId id = lowerValueDecl(*valueDecl, ctx);
            ctx.getBlock()->statements.push_back(IRDeclaration{id});
        }
        // else if (const auto* enumDecl = decl.as<EnumDecl>())
        //     lowerEnumDecl(*enumDecl, ctx);
    }

    FunctionId Lowerer::lowerFunctionDecl(const FunctionDecl &decl, LowerContext &ctx)
    {
        IRFunction function;
        function.id = ctx.output().nextId<FunctionId>();
        function.name = decl.name;

        for (const auto* param : decl.params)
        {
            IRParameter outParam;
            outParam.name = param->name;
            outParam.id = ctx.output().nextId<PlaceId>();
            outParam.type = param->type->resolvedType;
            function.parameters.push_back(outParam);
        }


        IRBlock& block = ctx.output().createBlock();
        function.body = block.id;

        const auto result = lowerBlockStmt(*decl.body, ctx.forBlock(block.id));
        if (result.reachable)
        {
            ctx.output().findBlock(result.exitBlock)->terminator = IRReturn{ std::nullopt };
        }

        ctx.output().functions().push_back(function);

        return function.id;
    }

    PlaceId Lowerer::lowerValueDecl(const ValueDecl &decl, const LowerContext &ctx)
    {
        IRVariable var{};
        var.id = ctx.output().nextId<PlaceId>();
        var.name = decl.name;
        var.type = decl.type->resolvedType;

        ctx.getBlock()->instructions.emplace_back(var);
        return var.id;
    }


    LowerResult Lowerer::lowerStmt(const Statement &stmt, const LowerContext &ctx)
    {
        if(const auto exprStmt = stmt.as<ExprStmt>())
        {
            const ValueId  id = lowerExpr(*exprStmt->expr, ctx);
            ctx.getBlock()->statements.emplace_back(IRExpression{id});
            return LowerResult {
                ctx.block(),
                true,
            };
        }
        if(const auto declStmt = stmt.as<DeclStmt>())
        {
            if (const auto valueDecl = declStmt->decl->as<ValueDecl>())
            {
                const PlaceId id = lowerValueDecl(*valueDecl, ctx);
                ctx.getBlock()->statements.emplace_back(IRDeclaration{id});
                return LowerResult {
                    ctx.block(),
                    true,
                };
            }
        }
        if(const auto blockStmt = stmt.as<BlockStmt>())
            return lowerBlockStmt(*blockStmt, ctx);
        if(const auto ifStmt = stmt.as<IfStmt>())
            return lowerIfStmt(*ifStmt, ctx);
        if(const auto whileStmt = stmt.as<WhileStmt>())
            return lowerWhileStmt(*whileStmt, ctx);
        if(const auto forStmt = stmt.as<ForStmt>())
            return lowerForStmt(*forStmt, ctx);
        if(const auto returnStmt = stmt.as<ReturnStmt>())
            return lowerReturnStmt(*returnStmt, ctx);
        if(stmt.is<BreakStmt>())
            return lowerBreakStmt(ctx);
        if(stmt.is<ContinueStmt>())
            return lowerContinueStmt(ctx);

        // TODO error
        return LowerResult {
            ctx.block(),
            false,
        };
    }

    LowerResult Lowerer::lowerIfStmt(const IfStmt &stmt, const LowerContext &ctx)
    {
        IRConditionalBranch branch;
        branch.condition = lowerExpr(*stmt.condition, ctx);

        const BlockId thenBlock = ctx.output().createBlock().id;
        BlockId elseBlock;
        const BlockId mergeBlock = ctx.output().createBlock().id;

        if (stmt.elseBranch)
            elseBlock = ctx.output().createBlock().id;
        else
            elseBlock = mergeBlock;

        const LowerResult thenResult = lowerStmt(*stmt.thenBranch, ctx.forBlock(thenBlock));
        std::optional<LowerResult> elseResult;

        if (stmt.elseBranch)
            elseResult = lowerStmt(*stmt.elseBranch, ctx.forBlock(elseBlock));

        bool thenContinues = thenResult.reachable;
        bool elseContinues = !elseResult || elseResult->reachable;

        if (!thenContinues && !elseContinues)
            return { ctx.block(), false };

        if (thenResult.reachable)
            ctx.output().findBlock(thenResult.exitBlock)->terminator = IRBranch{ mergeBlock };


        if (elseResult && elseResult->reachable)
            ctx.output().findBlock(elseResult->exitBlock)->terminator = IRBranch{ mergeBlock };

        return { mergeBlock, true };
    }

    LowerResult Lowerer::lowerReturnStmt(const ReturnStmt& stmt, const LowerContext& ctx)
    {
        std::optional<ValueId> value;

        if (stmt.expr)
        {
            value = lowerExpr(*stmt.expr, ctx);
        }

        ctx.output().findBlock(ctx.block())->terminator = IRReturn
        {
            .value = value
        };

        return {
            .exitBlock = ctx.block(),
            .reachable = false
        };
    }

    LowerResult Lowerer::lowerWhileStmt(const WhileStmt &stmt, const LowerContext &ctx)
    {
        IRWhile irWhile{};
        irWhile.condition = lowerExpr(*stmt.condition, ctx);

        IRBlock& block = ctx.output().createBlock();
        LowerResult result = lowerBlockStmt(*stmt.body, ctx.forBlock(block.id));

        irWhile.body = block.id;

        ctx.getBlock()->statements.emplace_back(irWhile);

        return {
            result.exitBlock,
            result.reachable // FIXME continue is not reachable
        };
    }

    LowerResult Lowerer::lowerForStmt(const ForStmt &stmt, const LowerContext &ctx)
    {
        IRFor irFor{};
        // TODO make sure is decl
        irFor.initializer = lowerValueDecl(*stmt.init->as<DeclStmt>()->decl->as<ValueDecl>(), ctx);
        irFor.condition = lowerExpr(*stmt.condition, ctx);

        IRBlock& block = ctx.output().createBlock();
        LowerResult result = lowerBlockStmt(*stmt.body, ctx.forBlock(block.id));

        irFor.body = block.id;

        ctx.getBlock()->statements.emplace_back(irFor);

        return {
            result.exitBlock,
            result.reachable // FIXME continue is not reachable
        };
    }

    LowerResult Lowerer::lowerContinueStmt(const LowerContext &ctx)
    {
        ctx.output().findBlock(ctx.block())->terminator = IRContinue{};

        return {
            .exitBlock = ctx.block(),
            .reachable = false
        };
    }

    LowerResult Lowerer::lowerBreakStmt(const LowerContext &ctx)
    {
        ctx.output().findBlock(ctx.block())->terminator = IRBreak{};

        return {
            .exitBlock = ctx.block(),
            .reachable = false
        };
    }

    LowerResult Lowerer::lowerBlockStmt(const BlockStmt &stmt, const LowerContext &ctx)
    {
        BlockId currentBlock = ctx.block();

        for (const auto* statement : stmt.statements)
        {
           const LowerResult result = lowerStmt(*statement, ctx.forBlock(currentBlock));

            if (!result.reachable)
            {
                return { result.exitBlock, false };
            }

            currentBlock = result.exitBlock;
        }

        return { currentBlock, true };
    }

    ValueId Lowerer::lowerExpr(const Expression &expr, const LowerContext &ctx)
    {
        if(auto* binaryExpr = expr.as<BinaryExpr>())
            return lowerBinaryExpr(*binaryExpr, ctx);
        if(auto* unaryExpr = expr.as<UnaryExpr>())
            return lowerUnaryExpr(*unaryExpr, ctx);
        if(auto* callExpr = expr.as<CallExpr>())
            return lowerCallExpr(*callExpr, ctx);
        if(auto* identifierExpr = expr.as<IdentifierExpr>())
            return lowerIdentifierExpr(*identifierExpr, ctx);
        // if(auto* indexExpr = expr.as<IndexExpr>())
        //     return lowerIndexExpr(*indexExpr, ctx);
        if(auto* literalExpr = expr.as<LiteralExpr>())
            return lowerLiteralExpr(*literalExpr, ctx);
        // if(auto* fieldAccessExpr = expr.as<FieldAccessExpr>())
        //     return lowerFieldAccessExpr(expression, *fieldAccessExpr, ctx);
        // if(auto* conversionExpr = expr.as<ConversionExpr>())
        //     return lowerConversionExpr(*conversionExpr, ctx);
        // if(auto* constructExpr = expr.as<ConstructExpr>())
        //     return constructExpr->type->resolvedType;

        return ValueId::Error;
    }

    ValueId Lowerer::lowerBinaryExpr(const BinaryExpr &expr, const LowerContext &ctx)
    {
        if (!isAssignment(expr.op))
        {
            IRBinary binary{};
            binary.op = expr.op;
            binary.lhs = lowerExpr(*expr.left, ctx);
            binary.rhs = lowerExpr(*expr.right, ctx);
            binary.result = ctx.output().nextId<ValueId>();

            ctx.getBlock()->instructions.emplace_back(binary);

            return binary.result;
        }

        ValueId value;
        TypeId type;

        if (expr.op != BinaryOp::Assign)
        {
            IRBinary binary{};
            binary.op = withoutAssignment(expr.op);
            binary.lhs = lowerExpr(*expr.left, ctx);
            binary.rhs = lowerExpr(*expr.right, ctx);
            binary.result = ctx.output().nextId<ValueId>();

            ctx.getBlock()->instructions.emplace_back(binary);

            value = binary.result;
            type = expr.resultType;
        }else
        {
            value = lowerExpr(*expr.right, ctx);
            type = expr.right->resultType;
        }


        IRStore store{};
        store.dst = lowerPlace(*expr.left, ctx);
        store.value = value;
        store.type = type;

        ctx.getBlock()->instructions.emplace_back(store);

        return store.value;
    }

    ValueId Lowerer::lowerUnaryExpr(const UnaryExpr &expr, const LowerContext &ctx)
    {
        IRUnary unary;
        unary.op = expr.op;
        unary.operand = lowerExpr(*expr.operand, ctx);

        unary.result = ctx.output().nextId<ValueId>();

        ctx.getBlock()->instructions.emplace_back(unary);

        return unary.result;
    }

    ValueId Lowerer::lowerCallExpr(const CallExpr &expr, const LowerContext &ctx)
    {
        IRCall call{};
        call.returnType = expr.resultType;
        call.function = m_functions.at(expr.functionDecl);

        for (const auto arg : expr.args)
        {
            call.arguments.push_back(lowerExpr(*arg, ctx));
        }

        call.result = ctx.output().nextId<ValueId>();

        ctx.getBlock()->instructions.emplace_back(call);

        return call.result;
    }

    ValueId Lowerer::lowerLiteralExpr(const LiteralExpr &expr, const LowerContext &ctx)
    {
        IRConstant constant{};
        constant.type = expr.resultType;
        constant.value = expr.value;

        constant.result = ctx.output().nextId<ValueId>();

        ctx.getBlock()->instructions.emplace_back(constant);

        return constant.result;
    }

    ValueId Lowerer::lowerIdentifierExpr(const IdentifierExpr &expr, const LowerContext &ctx)
    {
        auto decl = m_decls.get(expr.decl);

        if (auto valDecl = decl->as<ValueDecl>())
        {
            IRLoad load;
            load.result = ctx.output().nextId<ValueId>();
            load.src = ctx.getBlock()->findVar(valDecl->name);
            load.type = valDecl->type->resolvedType;
            return load.result;
        }

        return ValueId::Error;
    }

    PlaceId Lowerer::lowerPlace(const Expression &expr, const LowerContext &ctx)
    {
        // if(auto* binaryExpr = expr.as<BinaryExpr>())
        //     return lowerBinaryPlace(*binaryExpr, ctx);
        // if(auto* unaryExpr = expr.as<UnaryExpr>())
        //     return lowerUnaryPlace(*unaryExpr, ctx);
        // if(auto* callExpr = expr.as<CallExpr>())
        //     return lowerCallPlace(*callExpr, ctx);
        if(auto* identifierExpr = expr.as<IdentifierExpr>())
            return lowerIdentifierPlace(*identifierExpr, ctx);
        // if(auto* indexExpr = expr.as<IndexExpr>())
        //     return lowerIndexExpr(*indexExpr, ctx);
        // if(auto* literalExpr = expr.as<LiteralExpr>())
        //     return lowerLiteralExpr(*literalExpr, ctx);
        // if(auto* fieldAccessExpr = expr.as<FieldAccessExpr>())
        //     return lowerFieldAccessExpr(expression, *fieldAccessExpr, ctx);
        // if(auto* conversionExpr = expr.as<ConversionExpr>())
        //     return lowerConversionExpr(*conversionExpr, ctx);
        // if(auto* constructExpr = expr.as<ConstructExpr>())
        //     return constructExpr->type->resolvedType;

        return PlaceId::Error;
    }

    PlaceId Lowerer::lowerIdentifierPlace(const IdentifierExpr &expr, const LowerContext &ctx)
    {
        auto decl = m_decls.get(expr.decl);

        if (const auto valDecl = decl->as<ValueDecl>())
        {
            return ctx.getBlock()->findVar(valDecl->name);
        }

        return PlaceId::Error;
    }
}
