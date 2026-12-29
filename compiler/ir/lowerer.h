#pragma once
#include "irModule.h"
#include "../ast/declarations.h"
#include "../ast/statements.h"

namespace ionsl
{
    class LowerContext
    {
    public:
        LowerContext(IRModule& module) : m_output(&module) { }

        LowerContext forBlock(BlockId block) const
        {
            auto c = *this;
            c.m_block = block;
            return c;
        }

        [[nodiscard]] IRModule& output() const { return *m_output; }
        [[nodiscard]] BlockId block() const { return m_block; }
        [[nodiscard]] IRBlock* getBlock() const { return m_output->findBlock(m_block); }
    private:
        IRModule* m_output;
        BlockId m_block;
    };

    // TODO maybe add bool for continue/break or change reachable to enum
    struct LowerResult
    {
        BlockId exitBlock;
        bool reachable{};
    };

    class Lowerer
    {
    public:
        IRModule lower(const Module& input);
    private:
        DeclTable m_decls;
        std::unordered_map<DeclId, FunctionId> m_functions;

        void lowerDecl(const Declaration& decl, LowerContext& ctx);

        FunctionId lowerFunctionDecl(const FunctionDecl& decl, LowerContext& ctx);
        // StructId lowerStructDecl(const StructDecl& decl);
        PlaceId lowerValueDecl(const ValueDecl& decl, const LowerContext& ctx);
        // EnumId lowerEnumDecl(const EnumDecl& decl, LowerContext& ctx);

        LowerResult lowerStmt(const Statement& stmt, const LowerContext& ctx);
        LowerResult lowerIfStmt(const IfStmt& stmt, const LowerContext& ctx);
        LowerResult lowerReturnStmt(const ReturnStmt &stmt, const LowerContext &ctx);
        LowerResult lowerWhileStmt(const WhileStmt& stmt, const LowerContext &ctx);
        LowerResult lowerForStmt(const ForStmt& stmt, const LowerContext &ctx);
        LowerResult lowerContinueStmt(const LowerContext &ctx);
        LowerResult lowerBreakStmt(const LowerContext &ctx);
        LowerResult lowerBlockStmt(const BlockStmt& stmt, const LowerContext& ctx);

        ValueId lowerExpr(const Expression& expr, const LowerContext& ctx);
        ValueId lowerBinaryExpr(const BinaryExpr& expr, const LowerContext& ctx);
        ValueId lowerUnaryExpr(const UnaryExpr& expr, const LowerContext& ctx);
        ValueId lowerCallExpr(const CallExpr& expr, const LowerContext& ctx);
        ValueId lowerLiteralExpr(const LiteralExpr& expr, const LowerContext& ctx);
        ValueId lowerIdentifierExpr(const IdentifierExpr& expr, const LowerContext& ctx);

        PlaceId lowerPlace(const Expression& expr, const LowerContext& ctx);
        PlaceId lowerIdentifierPlace(const IdentifierExpr& expr, const LowerContext& ctx);
    };
}
