#pragma once
#include <variant>

#include "IRIDs.h"
#include "../ast/constantValue.h"
#include "../ast/symbol.h"
#include "../ast/type.h"
#include "../common/enums.h"

namespace ionsl
{
    struct IRVariable
    {
        PlaceId id;
        SymbolId name;
        TypeId type;
    };

    struct IRConstant
    {
        ValueId result;
        TypeId type;
        ConstantValue value;
    };

    struct IRBinary
    {
        BinaryOp op;
        ValueId lhs;
        ValueId rhs;

        ValueId result;
    };

    struct IRUnary
    {
        UnaryOp op;
        ValueId operand;

        ValueId result;
    };

    struct IRLoad
    {
        ValueId result;
        PlaceId src;
        TypeId type;
    };

    struct IRStore
    {
        PlaceId dst;
        ValueId value;
        TypeId type;
    };

    struct IRCall
    {
        ValueId result;
        TypeId type;
        FunctionId function;
        std::vector<ValueId> arguments;

    };

    struct IRAtomic
    {
        // AtomicOp op;
        std::optional<ValueId> result;
        TypeId type;
        PlaceId location;
        std::optional<ValueId> value;
    };

    struct IRCast
    {
        ValueId src;
        TypeId srcType;
        ValueId result;
        TypeId resultType;
    };

    struct IRBranch
    {
        BlockId block;
    };

    struct IRConditionalBranch
    {
        ValueId condition;
        BlockId thenBlock;
        BlockId elseBlock;
    };

    struct IRReturn
    {
        std::optional<ValueId> value;
    };

    struct IRUnreachable { };


    using IRInstruction = std::variant<
        IRConstant,
        IRBinary,
        IRUnary,
        IRLoad,
        IRStore,
        IRCall,
        IRAtomic,
        IRCast,
        IRVariable,
        IRBranch,
        IRConditionalBranch>;

    using IRTerminator = std::variant<IRReturn, IRBranch, IRConditionalBranch, IRUnreachable>;
}
