#include "hlslGenerator.h"

namespace ionsl
{
    void HlslGenerator::genStmt(const Statement &stmt, const CodeGenContext& ctx)
    {
        if(const auto block = stmt.as<BlockStmt>())
            genBlockStmt(*block, ctx);
        else if(const auto expr = stmt.as<ExprStmt>())
            genExprStmt(*expr, ctx);
        else if(const auto decl = stmt.as<DeclStmt>())
            genDecl(*decl->decl, ctx);
        else if(const auto ifStmt = stmt.as<IfStmt>())
            genIfStmt(*ifStmt, ctx);
        else if(const auto forStmt = stmt.as<ForStmt>())
            genForStmt(*forStmt, ctx);
        else if(const auto whileStmt = stmt.as<WhileStmt>())
            genWhileStmt(*whileStmt, ctx);
        else if(const auto returnStmt = stmt.as<ReturnStmt>())
            genReturnStmt(*returnStmt, ctx);
        else if(const auto breakStmt = stmt.as<BreakStmt>())
            genBreakStmt(*breakStmt, ctx);
        else if(const auto continueStmt = stmt.as<ContinueStmt>())
            genContinueStmt(*continueStmt, ctx);
    }

    void HlslGenerator::genExprStmt(const ExprStmt &stmt, const CodeGenContext& ctx)
    {
        genExpr(*stmt.expr, ctx);
        ctx.writer().write(";");
        ctx.writer().newline();
    }

    void HlslGenerator::genBlockStmt(const BlockStmt &stmt, const CodeGenContext& ctx)
    {
        ctx.writer().beginBlock();

        for(const auto s : stmt.statements)
        {
            genStmt(*s, ctx);
        }

        ctx.writer().endBlock();
    }

    void HlslGenerator::genIfStmt(const IfStmt &stmt, const CodeGenContext& ctx)
    {
        ctx.writer().write("if(");
        genExpr(*stmt.condition, ctx);
        ctx.writer().write(") ");
        genStmt(*stmt.thenBranch, ctx);

        if(stmt.elseBranch)
        {
            ctx.writer().write("else ");
            genStmt(*stmt.elseBranch, ctx);
        }
    }

    void HlslGenerator::genWhileStmt(const WhileStmt &stmt, const CodeGenContext& ctx)
    {
        ctx.writer().write("while(");
        genExpr(*stmt.condition, ctx);
        ctx.writer().write(")");
        genBlockStmt(*stmt.body, ctx);
    }

    void HlslGenerator::genForStmt(const ForStmt &stmt, const CodeGenContext& ctx)
    {
        ctx.writer().write("for(");
        genForStmtStmt(*stmt.init, ctx);
        ctx.writer().write("; ");
        genExpr(*stmt.condition, ctx);
        ctx.writer().write("; ");
        genExpr(*stmt.increment, ctx);
        ctx.writer().write(")");

        genBlockStmt(*stmt.body, ctx);
    }

    void HlslGenerator::genReturnStmt(const ReturnStmt &stmt, const CodeGenContext& ctx)
    {
        ctx.writer().write("return");
        if(stmt.expr)
        {
            ctx.writer().write(" ");
            genExpr(*stmt.expr, ctx);
        }
        ctx.writer().write(";");
        ctx.writer().newline();
    }

    void HlslGenerator::genBreakStmt(const BreakStmt &stmt, const CodeGenContext& ctx)
    {
        ctx.writer().writeLine("break;");
    }

    void HlslGenerator::genContinueStmt(const ContinueStmt &stmt, const CodeGenContext& ctx)
    {
        ctx.writer().writeLine("continue;");
    }
}