#include "semaContext.h"

namespace ionsl
{
    SemaContext SemaContext::asSpeculative() const
    {
        auto c = *this; c.speculative = true; return c;
    }

    SemaContext SemaContext::withScope(const ScopeId s) const
    {
        auto c = *this; c.scope = s; return c;
    }

    SemaContext SemaContext::withSubs(const std::unordered_map<DeclId, TypeId> &subs) const
    {
        auto c = *this;
        c.substitutions = &subs;
        return c;
    }


    SemaContext SemaContext::withExpectedReturnType(TypeId returnType) const
    {
        auto c = *this;
        c.expectedReturnType = returnType;
        return c;
    }
}
