#include "expressions.h"

namespace ionsl
{
    BinaryExpr* BinaryExpr::clone(Arena &arena) const
    {
        auto* newExpr = arena.create<BinaryExpr>();
        newExpr->span = span;
        newExpr->op = op;
        newExpr->left = left->clone(arena);
        newExpr->right = right->clone(arena);
        return newExpr;
    }

    UnaryExpr* UnaryExpr::clone(Arena &arena) const
    {
        auto* newExpr = arena.create<UnaryExpr>();
        newExpr->span = span;
        newExpr->op = op;
        newExpr->operand = operand->clone(arena);
        return newExpr;
    }

    LiteralExpr* LiteralExpr::clone(Arena &arena) const
    {
        auto* newExpr = arena.create<LiteralExpr>();
        newExpr->span = span;
        newExpr->value = value;
        return newExpr;
    }

    IdentifierExpr* IdentifierExpr::clone(Arena &arena) const
    {
        auto* newExpr = arena.create<IdentifierExpr>();
        newExpr->span = span;
        newExpr->name = name;
        newExpr->decl = decl;
        return newExpr;
    }

    InitListExpr * InitListExpr::clone(Arena &arena) const
    {
        auto* newExpr = arena.create<InitListExpr>();
        newExpr->span = span;

        for (const auto* element : elements)
        {
            newExpr->elements.push_back(element->clone(arena));
        }
        return newExpr;
    }

    CallExpr* CallExpr::clone(Arena &arena) const
    {
        auto* newExpr = arena.create<CallExpr>();
        newExpr->span = span;
        newExpr->callee = callee->clone(arena);

        for(const auto* arg : args)
            newExpr->args.push_back(arg->clone(arena));

        for(const auto* arg : genericArgs)
            newExpr->genericArgs.push_back(arg->clone(arena));

        return newExpr;
    }

    ConstructExpr * ConstructExpr::clone(Arena &arena) const
    {
        auto* newExpr = arena.create<ConstructExpr>();
        newExpr->span = span;
        newExpr->type = type->clone(arena);

        for(const auto* arg : args)
            newExpr->args.push_back(arg->clone(arena));

        return newExpr;
    }

    FieldAccessExpr* FieldAccessExpr::clone(Arena &arena) const
    {
        auto* newExpr = arena.create<FieldAccessExpr>();
        newExpr->span = span;
        newExpr->object = object->clone(arena);
        newExpr->member = member;
        newExpr->memberName = memberName;
        return newExpr;
    }

    SwizzleExpr* SwizzleExpr::clone(Arena &arena) const
    {
        auto* newExpr = arena.create<SwizzleExpr>();
        newExpr->span = span;
        newExpr->object = object->clone(arena);
        newExpr->indices = indices;
        return newExpr;
    }

    IndexExpr* IndexExpr::clone(Arena &arena) const
    {
        auto* newExpr = arena.create<IndexExpr>();
        newExpr->span = span;
        newExpr->index = index->clone(arena);
        newExpr->array = array->clone(arena);
        return newExpr;
    }

    ConversionExpr * ConversionExpr::clone(Arena &arena) const
    {
        auto* newExpr = arena.create<ConversionExpr>();
        newExpr->span = span;
        newExpr->kind = kind;
        newExpr->targetType = targetType;
        newExpr->operand = operand->clone(arena);
        return newExpr;
    }

    ErrorExpr* ErrorExpr::clone(Arena &arena) const
    {
        auto* newExpr = arena.create<ErrorExpr>();
        newExpr->span = span;
        return newExpr;
    }
}
