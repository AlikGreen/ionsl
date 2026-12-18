#include "declarations.h"

#include <random>

#include "expressions.h"
#include "statements.h"
#include "typeSyntax.h"

namespace ionsl
{

    ValueDecl* ValueDecl::clone(Arena &arena) const
    {
        auto* decl = arena.create<ValueDecl>();
        decl->span = span;
        decl->id = id;
        decl->attributes = attributes->clone(arena);
        decl->modifiers = modifiers;

        if(initializer)
            decl->initializer = initializer->clone(arena);

        decl->name = name;

        decl->type = type->clone(arena);

        return decl;
    }

    ImportDecl * ImportDecl::clone(Arena &arena) const
    {
        auto* decl = arena.create<ImportDecl>();
        decl->span = span;
        decl->id = id;
        decl->attributes = attributes->clone(arena);
        decl->name = name;

        decl->pathParts = pathParts;

        return decl;
    }

    FunctionDecl* FunctionDecl::clone(Arena &arena) const
    {
        auto* decl = arena.create<FunctionDecl>();
        decl->span = span;
        decl->id = id;
        decl->attributes = attributes->clone(arena);
        decl->modifiers = modifiers;
        decl->name = name;
        decl->scope = scope;
        decl->instantiationInfo = instantiationInfo;

        decl->returnType = returnType->clone(arena);

        for(const auto* param : params)
            decl->params.push_back(param->clone(arena));

        for(const auto* param : genericParams)
            decl->genericParams.push_back(param->clone(arena));

        if(body)
            decl->body = body->clone(arena);

        return decl;
    }

    ResourceDecl* ResourceDecl::clone(Arena &arena) const
    {
        auto* decl = arena.create<ResourceDecl>();
        decl->span = span;
        decl->id = id;
        decl->attributes = attributes->clone(arena);
        decl->name = name;
        decl->type = type;
        decl->space = space;
        decl->index = index;
        decl->access = access;
        decl->kind = kind;
        decl->usedBy = usedBy;
        return decl;
    }

    InterfaceDecl* InterfaceDecl::clone(Arena &arena) const
    {
        auto* decl = arena.create<InterfaceDecl>();
        decl->span = span;
        decl->id = id;
        decl->attributes = attributes->clone(arena);
        decl->name = name;

        for(const auto* method : methods)
            decl->methods.push_back(method->clone(arena));

        return decl;
    }

    ValueDecl* StructDecl::findField(const SymbolId name) const
    {
        for(const auto& field : fields)
        {
            if(field->name == name)
                return field;
        }

        return nullptr;
    }

    FunctionDecl * StructDecl::findMethod(const SymbolId name) const
    {
        for(const auto& method : methods)
        {
            if(method->name == name)
                return method;
        }

        return nullptr;
    }

    StructDecl* StructDecl::clone(Arena &arena) const
    {
        auto* decl = arena.create<StructDecl>();
        decl->span = span;
        decl->id = id;
        decl->attributes = attributes->clone(arena);
        decl->modifiers = modifiers;
        decl->name = name;
        decl->representation = representation;
        decl->scope = scope;
        decl->instantiationInfo = instantiationInfo;

        for(const auto* method : methods)
            decl->methods.push_back(method->clone(arena));

        for(const auto* field : fields)
            decl->fields.push_back(field->clone(arena));

        for(const auto* interface : interfaces)
            decl->interfaces.push_back(interface->clone(arena));

        for(const auto* param : genericParams)
            decl->genericParams.push_back(param->clone(arena));

        decl->resolvedInterfaces = resolvedInterfaces;

        return decl;
    }

    AliasDecl* AliasDecl::clone(Arena &arena) const
    {
        auto* decl = arena.create<AliasDecl>();
        decl->span = span;
        decl->name = name;
        decl->id = id;
        decl->attributes = attributes->clone(arena);
        decl->targetType = targetType->clone(arena);
        decl->scope = scope;

        for(const auto param : genericParams)
            decl->genericParams.push_back(param->clone(arena));


        return decl;
    }

    EnumMember* EnumMember::clone(Arena &arena) const
    {
        auto* decl = arena.create<EnumMember>();
        decl->span = span;
        decl->name = name;
        decl->id = id;
        decl->parentId = parentId;
        decl->attributes = attributes->clone(arena);

        if (initializer)
            decl->initializer = initializer->clone(arena);

        decl->value = value;
        return decl;
    }

    EnumDecl* EnumDecl::clone(Arena &arena) const
    {
        auto* decl = arena.create<EnumDecl>();
        decl->span = span;
        decl->name = name;
        decl->id = id;
        decl->attributes = attributes->clone(arena);

        if (decl->underlyingType)
            decl->underlyingType = underlyingType->clone(arena);

        for (const auto member : members)
            decl->members.push_back(member->clone(arena));

        decl->membersScope = membersScope;

        return decl;
    }

    AttributeDecl* AttributeDecl::clone(Arena &arena) const
    {
        auto* decl = arena.create<AttributeDecl>();
        decl->span = span;
        decl->id = id;

        decl->attributes = attributes->clone(arena);

        decl->name = name;

        for(const auto* field : fields)
            decl->fields.push_back(field->clone(arena));

        return decl;
    }

    ErrorDecl* ErrorDecl::clone(Arena &arena) const
    {
        auto* decl = arena.create<ErrorDecl>();
        decl->id = id;
        decl->name = name;
        decl->span = span;
        return decl;
    }

    TypeGenericParam* TypeGenericParam::clone(Arena &arena) const
    {
        auto* decl = arena.create<TypeGenericParam>();
        decl->span = span;
        decl->name = name;
        decl->id = id;
        decl->attributes = attributes->clone(arena);
        decl->constraints = constraints;
        return decl;
    }

    ValueGenericParam* ValueGenericParam::clone(Arena &arena) const
    {
        auto* decl = arena.create<ValueGenericParam>();
        decl->span = span;
        decl->name = name;
        decl->id = id;
        decl->type = type->clone(arena);
        decl->resolvedType = resolvedType;
        decl->attributes = attributes->clone(arena);
        return decl;
    }
}
