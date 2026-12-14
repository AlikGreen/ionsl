#pragma once
#include "../codeGenerator.h"
#include "../codeWriter.h"
#include "../../ast/declarations.h"
#include "../../ast/expressions.h"
#include "../../ast/statements.h"

namespace ionsl
{
class CodeGenContext
{
public:
    CodeGenContext withWriter(CodeWriter& codeWriter) const;
    CodeGenContext withParens(bool parens = true) const;

    CodeWriter& writer() const;
    bool parens() const;
private:
    CodeWriter* m_writer{};
    bool m_parens = false;
};

class HlslGenerator final : public CodeGenerator
{
public:
    explicit HlslGenerator(const Module &module, const SymbolTable& symbolTable, const TypeTable& typeTable)
        : CodeGenerator(module, symbolTable, typeTable) { }

    std::string generate() override;

private:
    void genDecl(const Declaration& decl, const CodeGenContext& ctx);
    bool genFunctionDecl(const FunctionDecl& decl, const CodeGenContext& ctx);
    bool genStructDecl(const StructDecl& decl, const CodeGenContext& ctx);
    void genInterfaceDecl(const InterfaceDecl& decl, const CodeGenContext& ctx);
    void genVarDeclHeader(const ValueDecl& decl, const CodeGenContext& ctx);
    void genVarDecl(const ValueDecl& decl, const CodeGenContext& ctx);
    void genEnumDecl(const EnumDecl& decl, const CodeGenContext& ctx);
    void genResourceDecl(const ResourceDecl& decl, const CodeGenContext& ctx);

    void genStmt(const Statement& stmt, const CodeGenContext& ctx);
    void genExprStmt(const ExprStmt& stmt, const CodeGenContext& ctx);
    void genBlockStmt(const BlockStmt& stmt, const CodeGenContext& ctx);
    void genIfStmt(const IfStmt& stmt, const CodeGenContext& ctx);
    void genWhileStmt(const WhileStmt& stmt, const CodeGenContext& ctx);
    void genForStmt(const ForStmt& stmt, const CodeGenContext& ctx);
    void genForStmtStmt(const Statement &stmt, const CodeGenContext& ctx);
    void genReturnStmt(const ReturnStmt& stmt, const CodeGenContext& ctx);
    void genBreakStmt(const BreakStmt& stmt, const CodeGenContext& ctx);
    void genContinueStmt(const ContinueStmt& stmt, const CodeGenContext& ctx);

    void genType(TypeId id, const CodeGenContext& ctx);
    void genVectorType(const VectorType& type, const CodeGenContext& ctx);
    void genMatrixType(const MatrixType& type, const CodeGenContext& ctx);
    void genPrimitiveType(PrimitiveKind kind, const CodeGenContext& ctx);
    void genEnumType(const EnumType& type, const CodeGenContext& ctx);
    void genStructType(const StructType& type, const CodeGenContext& ctx);
    void genArraySuffix(TypeId type, const CodeGenContext& ctx);

    void genExpr(const Expression& expr, const CodeGenContext& ctx);
    void genBinaryExpr(const BinaryExpr& expr, const CodeGenContext& ctx);
    void genUnaryExpr(const UnaryExpr& expr, const CodeGenContext& ctx);
    void genCallExpr(const CallExpr& expr, const CodeGenContext& ctx);
    void genConstructExpr(const ConstructExpr& expr, const CodeGenContext& ctx);
    void genConversionExpr(const ConversionExpr& expr, const CodeGenContext& ctx);
    void genIndexExpr(const IndexExpr& expr, const CodeGenContext& ctx);
    void genLiteralExpr(const LiteralExpr& expr, const CodeGenContext& ctx);
    void genFieldAccessExpr(const FieldAccessExpr& expr, const CodeGenContext& ctx);
    void genIdentifierExpr(const IdentifierExpr& expr, const CodeGenContext& ctx);
    void genSwizzleExpr(const SwizzleExpr& expr, const CodeGenContext& ctx);

    bool tryGenAttributedCall(const CallExpr &expr, const CodeGenContext &ctx);

    std::string toString(const AstNode& node);

    std::string opToString(BinaryOp op);
    std::string opToString(UnaryOp op);
    std::string constantIntToString(ConstantInt op);
    bool isPostfixOp(UnaryOp op);
    bool isAssignment(BinaryOp op);

    std::string convertAttribute(const Attribute& attribute);

    char componentIndexToChar(uint8_t index);

    bool isResourceDecl(const ValueDecl& decl);

    std::optional<std::string> getFormatString(const Declaration &decl);
    Declaration* getDecl(const Expression& expr);
};
}
