#pragma once
#include "IRFunction.h"
#include "irModule.h"
#include "../ast/symbol.h"
#include "../ast/type.h"

namespace ionsl
{
    class IRBuilder
    {
    public:
        FunctionId beginFunction(SymbolId name, TypeId returnType, const std::vector<IRParameter> &parameters);
        void endFunction(BlockId entryBlock);

        BlockId createBlock();
        void setInsertBlock(BlockId id);
        IRBlock& currentBlock();

        void addInstruction(const IRInstruction &instruction);
        ValueId addBinary(ValueId lhs, ValueId rhs, BinaryOp op);
        ValueId addUnary(ValueId operand, UnaryOp op);
        ValueId addConstant(TypeId type, const ConstantValue &value);
        ValueId addCall(TypeId type, FunctionId function, const std::vector<ValueId> &args);
        ValueId addLoad(PlaceId src, TypeId type);

        PlaceId addVariable(SymbolId name, TypeId type);

        IRParameter createParameter(SymbolId name, TypeId type);

        IRModule module() const;
    private:
        IRModule m_module;

        std::optional<IRFunction> m_currentFunction;
        IRBlock* m_insertBlock{};
    };
}
