#pragma once
#include <typeindex>
#include <vector>

#include "irFunction.h"
#include "irInstructions.h"

namespace ionsl
{
    class IRModule
    {
    public:
        [[nodiscard]] const std::vector<IRFunction>& functions() const { return m_functions; }
        std::vector<IRFunction>& functions() { return m_functions; }

        template<typename T>
        T nextId()
        {
            return T{m_nextIds[typeid(T)]++};
        }
    private:
        std::vector<IRFunction> m_functions;

        std::unordered_map<std::type_index, uint32_t> m_nextIds;
    };
}
