#pragma once

#include "astNode.h"
#include "attribute.h"
#include "decl.h"
#include "scopeTable.h"
#include "type.h"
#include "typeSyntax.h"

#include "../common/arena.h"

namespace ionsl
{
    class GenericParam;
    class TypeSyntax;
class TypeArgument;

class Expression;
class BlockStmt;
class  Declaration : public AstNode
{
public:
    Attributes* attributes{};
    DeclId id{};
    SymbolId name{};

    Declaration* clone(Arena& arena) const override = 0;
};

class ValueDecl  final : public Declaration
{
public:
    TypeSyntax* type{};
    Expression* initializer{};
    Modifiers modifiers{};

    ValueDecl* clone(Arena &arena) const override;
};

class ImportDecl  final : public Declaration
{
public:
    std::vector<SymbolId> pathParts;

    ImportDecl* clone(Arena &arena) const override;
};

struct InstantiationInfo
{
    DeclId generic;
    std::vector<TypeId> args;
};

class FunctionDecl final : public Declaration
{
public:
    TypeSyntax* returnType;
    std::vector<ValueDecl*> params;

    std::vector<GenericParam*> genericParams;
    std::optional<InstantiationInfo> instantiationInfo;

    ScopeId scope = ScopeId::Error;
    BlockStmt* body;
    Modifiers modifiers{};

    FunctionDecl* clone(Arena &arena) const override;
};

class ResourceDecl final : public Declaration
{
public:
    TypeId type;
    uint32_t space, index;
    ResourceAccess access;
    ResourceKind kind;
    std::vector<DeclId> usedBy;

    ResourceDecl* clone(Arena &arena) const override;
};

class InterfaceDecl final : public Declaration
{
public:
    std::vector<FunctionDecl*> methods;

    InterfaceDecl* clone(Arena &arena) const override;
};


class StructDecl final : public Declaration
{
public:
    ScopeId scope;
    Modifiers modifiers{};
    Representation representation;
    std::vector<TypeId> resolvedInterfaces;
    std::vector<TypeSyntax*> interfaces;

    std::vector<GenericParam*> genericParams;
    std::optional<InstantiationInfo> instantiationInfo;

    std::vector<ValueDecl*> fields;
    std::vector<FunctionDecl*> methods;

    [[nodiscard]] ValueDecl* findField(SymbolId name) const;
    [[nodiscard]] FunctionDecl* findMethod(SymbolId name) const;
    StructDecl* clone(Arena &arena) const override;
};

class AliasDecl final : public Declaration
{
public:
    std::vector<GenericParam*> genericParams;
    TypeSyntax* targetType = nullptr;
    ScopeId scope = ScopeId::Error;

    AliasDecl* clone(Arena &arena) const override;
};

class EnumMember : public Declaration
{
public:
    Expression* initializer{};
    ConstantInt value;
    DeclId parentId;

    EnumMember* clone(Arena &arena) const override;
};

class EnumDecl final : public Declaration
{
public:
    TypeSyntax* underlyingType;
    std::vector<EnumMember*> members;
    ScopeId membersScope = ScopeId::Error;

    EnumDecl* clone(Arena &arena) const override;
};

class AttributeDecl final : public Declaration
{
public:
    std::vector<ValueDecl*> fields;

    AttributeDecl* clone(Arena &arena) const override;
};

class ErrorDecl final : public Declaration
{
public:
    ErrorDecl()
    {

    }
    ErrorDecl* clone(Arena &arena) const override;
};

class GenericParam : public Declaration
{
public:
    GenericParam* clone(Arena& arena) const override = 0;
};

class TypeGenericParam final : public GenericParam
{
public:
    std::vector<QualifiedName> constraints{};

    TypeGenericParam* clone(Arena& arena) const override;
};

class ValueGenericParam final : public GenericParam
{
public:
    TypeSyntax* type{};
    TypeId resolvedType = TypeId::Error;

    ValueGenericParam* clone(Arena& arena) const override;
};
}
