#pragma once
#include <cstdint>

namespace ionsl
{
    class ValueId
    {
    public:
        ValueId() = default;
        explicit constexpr ValueId(const uint32_t val) : m_value(val) { }

        [[nodiscard]] uint32_t value() const { return m_value; }
        friend constexpr bool operator==(ValueId, ValueId) = default;

        static const ValueId Error;
    private:
        uint32_t m_value = 0;
    };

    class PlaceId
    {
    public:
        PlaceId() = default;
        explicit constexpr PlaceId(const uint32_t val) : m_value(val) { }

        [[nodiscard]] uint32_t value() const { return m_value; }
        friend constexpr bool operator==(PlaceId, PlaceId) = default;

        static const PlaceId Error;
    private:
        uint32_t m_value = 0;
    };

    class BlockId
    {
    public:
        BlockId() = default;
        explicit constexpr BlockId(const uint32_t val) : m_value(val) { }

        [[nodiscard]] uint32_t value() const { return m_value; }
        friend constexpr bool operator==(BlockId, BlockId) = default;

        static const BlockId Error;
    private:
        uint32_t m_value = 0;
    };

    class FunctionId
    {
    public:
        FunctionId() = default;
        explicit constexpr FunctionId(const uint32_t val) : m_value(val) { }

        [[nodiscard]] uint32_t value() const { return m_value; }
        friend constexpr bool operator==(FunctionId, FunctionId) = default;

        static const FunctionId Error;
    private:
        uint32_t m_value = 0;
    };
}
