#pragma once
#include <variant>

#include "IRIDs.h"
#include "../ast/symbol.h"
#include "../ast/type.h"
#include "../common/enums.h"

namespace ionsl
{
    struct IRConditionalBranch
    {
        ValueId condition;
        BlockId thenBlock;
        std::optional<BlockId> elseBlock;
    };

    struct IRFor
    {
        PlaceId initializer;
        ValueId condition;
        ValueId increment;
        BlockId body;
    };

    struct IRWhile
    {
        ValueId condition;
        BlockId body;
    };

    struct IRReturn
    {
        std::optional<ValueId> value;
    };

    struct IRBreak
    {

    };

    struct IRContinue
    {

    };

    struct IRExpression
    {
        ValueId id;
    };

    struct IRDeclaration
    {
        PlaceId id;
    };

    struct IRBranch
    {
        BlockId block;
    };

    using IRStatement = std::variant<IRExpression, IRDeclaration, IRConditionalBranch, IRReturn, IRBreak, IRContinue, IRBranch, IRFor, IRWhile>;
}
