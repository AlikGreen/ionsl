#pragma once
#include <span>

#include "../ast/scopeTable.h"
#include "../ast/type.h"

namespace ionsl
{
class GenericParam;

struct SemaContext
{
    ScopeId scope{};
    const std::unordered_map<DeclId, TypeId>* substitutions = nullptr;
    TypeId expectedReturnType = TypeId::Error;
    bool speculative;

    [[nodiscard]] SemaContext asSpeculative() const;
    [[nodiscard]] SemaContext withScope(ScopeId s) const;
    [[nodiscard]] SemaContext withSubs(const std::unordered_map<DeclId, TypeId>& subs) const;
    [[nodiscard]] SemaContext withExpectedReturnType(TypeId returnType) const;
};
}
