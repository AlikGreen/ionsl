#pragma once
#include "irBuilder.h"
#include "irModule.h"
#include "../ast/declarations.h"
#include "../ast/statements.h"

namespace ionsl
{
    struct LoopCtx
    {
        BlockId continueBlock;
        BlockId exitBlock;
    };

    struct ScopeCtx
    {
        std::unordered_map<SymbolId, PlaceId> variables;
    };

    class Lowerer
    {
    public:
        IRModule lower(const Module& input);
    private:
        DeclTable m_decls;
        std::unordered_map<DeclId, FunctionId> m_functions;
        std::vector<LoopCtx> m_loopStack;
        std::vector<ScopeCtx> m_scopeStack;
        IRBuilder m_builder;

        void lowerDecl(const Declaration& decl);

        void lowerFunctionDecl(const FunctionDecl& decl);
        // StructId lowerStructDecl(const StructDecl& decl);
        PlaceId lowerValueDecl(const ValueDecl& decl);
        // EnumId lowerEnumDecl(const EnumDecl& decl, LowerContext& ctx);

        void lowerStmt(const Statement& stmt);
        void lowerIfStmt(const IfStmt& stmt);
        void lowerReturnStmt(const ReturnStmt &stmt);
        void lowerWhileStmt(const WhileStmt& stmt);
        void lowerForStmt(const ForStmt& stmt);
        void lowerContinueStmt();
        void lowerBreakStmt();
        void lowerBlockStmt(const BlockStmt& stmt);

        ValueId lowerExpr(const Expression& expr);
        ValueId lowerBinaryExpr(const BinaryExpr& expr);
        ValueId lowerUnaryExpr(const UnaryExpr& expr);
        ValueId lowerCallExpr(const CallExpr& expr);
        ValueId lowerLiteralExpr(const LiteralExpr& expr);
        ValueId lowerIdentifierExpr(const IdentifierExpr& expr);

        PlaceId lowerPlace(const Expression& expr);
        PlaceId lowerIdentifierPlace(const IdentifierExpr& expr);

        PlaceId findVar(SymbolId name) const;
    };
}
