#pragma once
#include <typeindex>
#include <vector>

#include "IRFunction.h"
#include "IRInstructions.h"

namespace ionsl
{
    class IRModule
    {
    public:
        [[nodiscard]] const std::vector<IRBlock>& blocks() const { return m_blocks; }
        std::vector<IRBlock>& blocks() { return m_blocks; }

        [[nodiscard]] const std::vector<IRFunction>& functions() const { return m_functions; }
        std::vector<IRFunction>& functions() { return m_functions; }

        IRBlock* findBlock(const BlockId id)
        {
            for (auto& block : m_blocks)
                if (block.id == id)
                    return &block;

            return nullptr;
        }

        IRBlock& createBlock()
        {
            m_blocks.emplace_back(nextId<BlockId>());
            return m_blocks.back();
        }

        template<typename T>
        T nextId()
        {
            return T{m_nextIds[typeid(T)]++};
        }
    private:
        std::vector<IRBlock> m_blocks;
        std::vector<IRFunction> m_functions;

        std::unordered_map<std::type_index, uint32_t> m_nextIds;
    };
}
