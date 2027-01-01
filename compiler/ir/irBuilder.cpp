#include "irBuilder.h"

namespace ionsl
{
    FunctionId IRBuilder::beginFunction(const SymbolId name, const TypeId returnType, const std::vector<IRParameter> &parameters)
    {
        // todo if ir function already has a value its probably an error

        m_currentFunction = IRFunction{};
        m_currentFunction->name = name;
        m_currentFunction->returnType = returnType;
        m_currentFunction->parameters = parameters;

        m_currentFunction->id = m_module.nextId<FunctionId>();

        return m_currentFunction->id;
    }

    void IRBuilder::endFunction(const BlockId entryBlock)
    {
        m_currentFunction->entry = entryBlock;
        m_module.functions().push_back(*m_currentFunction); // todo check for nullopt before dereference
        m_currentFunction = std::nullopt;
    }

    BlockId IRBuilder::createBlock()
    {
        // todo if ir block already has a value its probably an error

        IRBlock block{};
        block.id = m_module.nextId<BlockId>();
        m_currentFunction->blocks.push_back(block);

        return block.id;
    }

    void IRBuilder::setInsertBlock(const BlockId id)
    {
        for (auto& block : m_currentFunction->blocks)
        {
            if (block.id == id)
                m_insertBlock = &block;
        }

        if (m_insertBlock->id != id)
            m_insertBlock = nullptr; // TODO error
    }

    IRBlock & IRBuilder::currentBlock()
    {
        return *m_insertBlock;
    }

    void IRBuilder::addInstruction(const IRInstruction &instruction)
    {
        // todo check for nullopt
        m_insertBlock->instructions.push_back(instruction);
    }

    ValueId IRBuilder::addBinary(const ValueId lhs, const ValueId rhs, const BinaryOp op)
    {
        IRBinary binary{};
        binary.result = m_module.nextId<ValueId>();
        binary.lhs = lhs;
        binary.rhs = rhs;
        binary.op = op;
        addInstruction(binary);
        return binary.result;
    }

    ValueId IRBuilder::addUnary(const ValueId operand, const UnaryOp op)
    {
        IRUnary unary{};
        unary.result = m_module.nextId<ValueId>();
        unary.operand = operand;
        unary.op = op;
        addInstruction(unary);
        return unary.result;
    }

    ValueId IRBuilder::addConstant(const TypeId type, const ConstantValue &value)
    {
        IRConstant constant{};
        constant.result = m_module.nextId<ValueId>();
        constant.type = type;
        constant.value = value;
        addInstruction(constant);
        return constant.result;
    }

    ValueId IRBuilder::addCall(const TypeId type, const FunctionId function, const std::vector<ValueId> &args)
    {
        IRCall call{};
        call.result = m_module.nextId<ValueId>();
        call.type = type;
        call.function = function;
        call.arguments = args;
        addInstruction(call);
        return call.result;
    }

    ValueId IRBuilder::addLoad(const PlaceId src, const TypeId type)
    {
        IRLoad load{};
        load.result = m_module.nextId<ValueId>();
        load.src = src;
        load.type = type;
        addInstruction(load);
        return load.result;
    }

    PlaceId IRBuilder::addVariable(const SymbolId name, const TypeId type)
    {
        IRVariable var{};
        var.id = m_module.nextId<PlaceId>();
        var.name = name; // TODO maybe change name if already taken
        var.type = type;
        m_currentFunction->variables.push_back(var);
        return var.id;
    }

    IRParameter IRBuilder::createParameter(const SymbolId name, const TypeId type)
    {
        IRParameter param;
        param.name = name;
        param.type = type;
        param.id = m_module.nextId<PlaceId>();
        return param;
    }

    IRModule IRBuilder::module() const
    {
        return m_module;
    }
}
