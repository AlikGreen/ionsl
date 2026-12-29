#pragma once
#include <vector>

#include "IRIDs.h"
#include "IRInstructions.h"
#include "irStatement.h"
#include "../ast/symbol.h"

namespace ionsl
{
    struct IRBlock
    {
        BlockId id;
        std::vector<IRInstruction> instructions;
        std::vector<IRStatement> statements;
        IRStatement terminator;

        // TODO improve
        PlaceId findVar(SymbolId name)
        {
            for (const auto& statement : statements)
            {
                auto declStmt = std::get_if<IRDeclaration>(&statement);
                if (!declStmt) continue;

                for (const auto& instruction : instructions)
                {
                    auto varInst = std::get_if<IRVariable>(&instruction);
                    if (!varInst) continue;

                    if (varInst->name == name && varInst->id == declStmt->id)
                        return declStmt->id;
                }
            }

            return PlaceId::Error;
        }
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
        BlockId body;
    };
}
