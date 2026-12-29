#pragma once
#include "astNode.h"
#include "decl.h"
#include "constantValue.h"
#include "qualifiedName.h"
#include "symbol.h"
#include "type.h"
#include "typeSyntax.h"
#include "../common/arena.h"
#include "../common/enums.h"

namespace ionsl
{
class Expression : public AstNode
{
public:
    Expression* clone(Arena& arena) const override = 0;

    TypeId resultType = TypeId::Error;
};

class BinaryExpr final : public Expression
{
public:
    BinaryOp op = BinaryOp::Add;
    Expression* left{};
    Expression* right{};

    BinaryExpr* clone(Arena &arena) const override;
};

class UnaryExpr final : public Expression
{
public:
    UnaryOp op = UnaryOp::Negate;
    Expression* operand{};

    UnaryExpr* clone(Arena &arena) const override;
};

class LiteralExpr final : public Expression
{
public:
    ConstantValue value;

    LiteralExpr* clone(Arena &arena) const override;
};

class IdentifierExpr final : public Expression
{
public:
    QualifiedName name;
    DeclId decl{};

    IdentifierExpr* clone(Arena &arena) const override;
};

class InitListExpr final : public Expression
{
public:
    std::vector<Expression*> elements;

    InitListExpr* clone(Arena &arena) const override;
};

class CallExpr final : public Expression
{
public:
    Expression* callee{};
    std::vector<Expression*> args{};
    std::vector<TypeArgument*> genericArgs{};
    DeclId functionDecl = DeclId::Error;

    CallExpr* clone(Arena &arena) const override;
};

class ConstructExpr final : public Expression
{
public:
    TypeSyntax* type{};
    std::vector<Expression*> args{};

    ConstructExpr* clone(Arena &arena) const override;
};

class FieldAccessExpr final : public Expression
{
public:
    Expression* object{};
    DeclId member{};
    SymbolId memberName = SymbolId::Invalid;

    FieldAccessExpr* clone(Arena &arena) const override;
};

class SwizzleExpr final : public Expression
{
public:
    Expression* object{};
    std::vector<uint8_t> indices;

    SwizzleExpr* clone(Arena &arena) const override;
};

class IndexExpr final : public Expression
{
public:
    Expression* array{};
    Expression* index{};

    IndexExpr* clone(Arena &arena) const override;
};

enum class ConversionKind
{
    Implicit,
    Explicit
};

class ConversionExpr final : public Expression
{
public:
    Expression* operand{};
    TypeId targetType = TypeId::Error;
    ConversionKind kind = ConversionKind::Implicit;

    ConversionExpr* clone(Arena &arena) const override;
};

class ErrorExpr final : public Expression
{
public:
    ErrorExpr* clone(Arena &arena) const override;
};
}
