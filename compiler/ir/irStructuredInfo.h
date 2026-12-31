#pragma once

#include "irFunction.h"
#include "irInstructions.h"

namespace ionsl
{
    struct IRLoopInfo
    {
        BlockId continueBlock; // conditional check
        BlockId mergeBlock;
    };

    struct IRSelectionInfo
    {
        BlockId mergeBlock;
    };

    using IRStructuredInfo = std::variant<IRSelectionInfo, IRLoopInfo>;
}
