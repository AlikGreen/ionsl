#include "hlslGenerator.h"
#include "../stringFormatter.h"

namespace ionsl
{
    void HlslGenerator::genExpr(const Expression &expr, const CodeGenContext& ctx)
    {
        if(const auto binary = expr.as<BinaryExpr>())
            genBinaryExpr(*binary, ctx);
        else if(const auto unary = expr.as<UnaryExpr>())
            genUnaryExpr(*unary, ctx);
        else if(const auto call = expr.as<CallExpr>())
            genCallExpr(*call, ctx);
        else if(const auto construct = expr.as<ConstructExpr>())
            genConstructExpr(*construct, ctx);
        else if(const auto conversion = expr.as<ConversionExpr>())
            genConversionExpr(*conversion, ctx);
        else if(const auto index = expr.as<IndexExpr>())
            genIndexExpr(*index, ctx);
        else if(const auto literal = expr.as<LiteralExpr>())
            genLiteralExpr(*literal, ctx);
        else if(const auto fieldAccess = expr.as<FieldAccessExpr>())
            genFieldAccessExpr(*fieldAccess, ctx);
        else if(const auto identifier = expr.as<IdentifierExpr>())
            genIdentifierExpr(*identifier, ctx);
        else if(const auto swizzle = expr.as<SwizzleExpr>())
            genSwizzleExpr(*swizzle, ctx);
    }

    void HlslGenerator::genBinaryExpr(const BinaryExpr &expr, const CodeGenContext& ctx)
    {
        if(ctx.parens())
            ctx.writer().write("(");

        genExpr(*expr.left, ctx.withParens(!isAssignment(expr.op)));
        ctx.writer().write(" {} ", opToString(expr.op));
        genExpr(*expr.right, ctx.withParens(!isAssignment(expr.op)));

        if(ctx.parens())
            ctx.writer().write(")");
    }

    void HlslGenerator::genUnaryExpr(const UnaryExpr &expr, const CodeGenContext& ctx)
    {
        if(!isPostfixOp(expr.op))
            ctx.writer().write(opToString(expr.op));

        genExpr(*expr.operand, ctx.withParens());

        if(isPostfixOp(expr.op))
            ctx.writer().write(opToString(expr.op));
    }

    void HlslGenerator::genCallExpr(const CallExpr &expr, const CodeGenContext& ctx)
    {
        if (tryGenAttributedCall(expr, ctx))
            return;

        genExpr(*expr.callee, ctx.withParens());

        ctx.writer().write("(");

        ctx.writer().writeSeparated(expr.args, ", ", [this, &ctx](Expression* arg)
        {
            genExpr(*arg, ctx);
        });

        ctx.writer().write(")");
    }

    void HlslGenerator::genConstructExpr(const ConstructExpr &expr, const CodeGenContext& ctx)
    {
        genType(expr.type->resolvedType, ctx);

        ctx.writer().write("(");

        ctx.writer().writeSeparated(expr.args, ", ", [this, &ctx](Expression* arg)
        {
            genExpr(*arg, ctx);
        });

        ctx.writer().write(")");
    }

    void HlslGenerator::genConversionExpr(const ConversionExpr& expr, const CodeGenContext& ctx)
    {
        if (expr.kind == ConversionKind::Explicit)
        {
            ctx.writer().write("(");
            genType(expr.targetType, ctx);
            ctx.writer().write(")");
            ctx.writer().write("(");
        }
        genExpr(*expr.operand, ctx.withParens());
        if (expr.kind == ConversionKind::Explicit)
            ctx.writer().write(")");
    }

    void HlslGenerator::genIndexExpr(const IndexExpr &expr, const CodeGenContext& ctx)
    {
        genExpr(*expr.array, ctx.withParens());
        ctx.writer().write("[");
        genExpr(*expr.index, ctx);
        ctx.writer().write("]");
    }

    void HlslGenerator::genLiteralExpr(const LiteralExpr &expr, const CodeGenContext& ctx)
    {
        std::visit([&ctx](const auto& arg)
        {
            using T = std::decay_t<decltype(arg)>;

            if constexpr(std::is_same_v<T, ConstantInt>)
            {
                if (arg.kind == IntKind::Unsigned)
                    ctx.writer().write("{}u", arg.value);
                else
                    ctx.writer().write("{}", static_cast<int64_t>(arg.value));
            }
            if constexpr(std::is_same_v<T, ConstantFloat>)
            {
                if (arg.kind == FloatKind::Double)
                    ctx.writer().write("{}", arg.value);
                else
                    ctx.writer().write("{}", static_cast<float>(arg.value));
            }
            if constexpr(std::is_same_v<T, std::string>)
                ctx.writer().write("{}", arg);
            if constexpr(std::is_same_v<T, bool>)
            {
                if(arg)
                    ctx.writer().write("true");
                else
                    ctx.writer().write("false");
            }

        }, expr.value);
    }

    void HlslGenerator::genFieldAccessExpr(const FieldAccessExpr &expr, const CodeGenContext& ctx)
    {
        genExpr(*expr.object, ctx);
        ctx.writer().write(".");
        ctx.writer().writeSymbol(expr.memberName);
    }

    void HlslGenerator::genIdentifierExpr(const IdentifierExpr &expr, const CodeGenContext& ctx)
    {
        ctx.writer().writeSeparated(expr.name.parts, "::", [&ctx](SymbolId id)
        {
            ctx.writer().writeSymbol(id);
        });
    }

    void HlslGenerator::genSwizzleExpr(const SwizzleExpr &expr, const CodeGenContext& ctx)
    {
        genExpr(*expr.object, ctx.withParens());
        ctx.writer().write(".");

        for (const uint8_t index : expr.indices)
            ctx.writer().write(componentIndexToChar(index));
    }

    std::string HlslGenerator::getAttribFuncName(const FunctionDecl &func)
    {
        return std::format("{}_{:x}",  m_symbols.get(func.name), func.id.value());
    }

    // TODO make work with identifier callees
    bool HlslGenerator::tryGenAttributedCall(const CallExpr& expr, const CodeGenContext& ctx)
    {
        const FieldAccessExpr* fieldAccess = expr.callee->as<FieldAccessExpr>();

        if (!fieldAccess)
            return false;

        const auto func = *m_declTable.get(fieldAccess->member)->as<FunctionDecl>();

        const auto formatInfo = getFormatString(func);

        if (!formatInfo)
            return false;

        std::string formatString = formatInfo->string;

        if (formatInfo->type == FormatType::Expr)
        {
            StringFormatter formatter{};
            formatter.addSubstitution("this", toString(*fieldAccess->object));

            for (size_t i = 0; i < expr.args.size(); ++i)
            {
                formatter.addSubstitution(m_symbols.get(func.params[i]->name), toString(*expr.args[i]));
            }

            ctx.writer().write(formatter.format(formatString));
        }else
        {
            std::string funcName = getAttribFuncName(func);

            ctx.writer().write("{}(", funcName);
            genExpr(*fieldAccess->object, ctx);
            ctx.writer().write(", ");

            for (size_t i = 0; i < expr.args.size(); i++)
            {
                genExpr(*expr.args[i], ctx);
                if (i != expr.args.size() - 1)
                    ctx.writer().write(", ");
            }
            ctx.writer().write(')');
        }

        return true;
    }
}
