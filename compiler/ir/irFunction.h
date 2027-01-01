#pragma once
#include <vector>

#include "IRIDs.h"
#include "IRInstructions.h"
#include "../ast/symbol.h"

namespace ionsl
{
    struct IRBlock
    {
        BlockId id;
        std::vector<IRInstruction> instructions;
        std::optional<IRTerminator> terminator;
    };

    struct IRParameter
    {
        PlaceId id;
        SymbolId name;
        TypeId type;
    };

    struct IRFunction
    {
        FunctionId id;
        SymbolId name;

        TypeId returnType;
        std::vector<IRParameter> parameters;

        BlockId entry;
        std::vector<IRBlock> blocks;
        std::vector<IRVariable> variables;

    };
}
