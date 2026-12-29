#pragma once
#include <cstdint>
#include <optional>

#include "../lexer/token.h"

namespace ionsl
{
    enum class ShaderStage
    {
        Vertex, Pixel, Geometry, Mesh, Hull, Amplification, Compute, Unknown
    };

    enum class ResourceAccess
    {
        ReadOnly, ReadWrite
    };

    enum class ResourceKind
    {
        ConstantBuffer, PushConstant, StorageBuffer, Texture,
    };

    enum class BinaryOp : uint8_t
    {
        Add,
        Subtract,
        Multiply,
        Divide,
        Modulo,

        Equal,
        NotEqual,
        Less,
        LessEqual,
        Greater,
        GreaterEqual,

        LogicalAnd,
        LogicalOr,

        BitwiseAnd,
        BitwiseOr,
        BitwiseXor,
        ShiftLeft,
        ShiftRight,

        Assign,
        ModuloAssign,
        AddAssign,
        SubAssign,
        MulAssign,
        DivAssign,
        BitwiseAndAssign,
        BitwiseOrAssign,
        BitwiseXorAssign,
        ShiftLeftAssign,
        ShiftRightAssign,
    };

    std::optional<BinaryOp> tokenToBinaryOp(TokenKind type);
    bool isAssignment(BinaryOp op);
    BinaryOp withoutAssignment(BinaryOp op);

    enum class UnaryOp : uint8_t
    {
        Negate,
        LogicalNot,
        BitwiseNot,
        PreIncrement,
        PreDecrement,
        PostIncrement,
        PostDecrement
    };

    enum class AccessModifier : uint8_t
    {
        None,
        Private,
        Public,
    };

    enum class MutabilityModifier : uint8_t
    {
        None,
        Mutable,
        Const,
    };


    struct Modifiers
    {
        AccessModifier access = AccessModifier::None;
        MutabilityModifier mutability = MutabilityModifier::None;
    };

    enum class Representation
    {
        Default, Transparent
    };
}
