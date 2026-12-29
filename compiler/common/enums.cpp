#include "enums.h"

namespace ionsl
{
    std::optional<BinaryOp> tokenToBinaryOp(TokenKind type)
    {
        switch (type)
        {
            case TokenKind::Plus:             return BinaryOp::Add;
            case TokenKind::Minus:            return BinaryOp::Subtract;
            case TokenKind::Star:             return BinaryOp::Multiply;
            case TokenKind::Slash:            return BinaryOp::Divide;
            case TokenKind::EqualEqual:       return BinaryOp::Equal;
            case TokenKind::ExclamationEqual: return BinaryOp::NotEqual;
            case TokenKind::LAngle:             return BinaryOp::Less;
            case TokenKind::LessEqual:        return BinaryOp::LessEqual;
            case TokenKind::RAngle:          return BinaryOp::Greater;
            case TokenKind::GreaterEqual:     return BinaryOp::GreaterEqual;
            case TokenKind::AmpAmp:           return BinaryOp::LogicalAnd;
            case TokenKind::PipePipe:         return BinaryOp::LogicalOr;

            case TokenKind::Percent:          return BinaryOp::Modulo;
            case TokenKind::PercentEqual:         return BinaryOp::ModuloAssign;

            case TokenKind::Equal:            return BinaryOp::Assign;
            case TokenKind::PlusEqual:        return BinaryOp::AddAssign;
            case TokenKind::MinusEqual:       return BinaryOp::SubAssign;
            case TokenKind::StarEqual:        return BinaryOp::MulAssign;
            case TokenKind::SlashEqual:       return BinaryOp::DivAssign;

            case TokenKind::AmpEqual:         return BinaryOp::BitwiseAndAssign;
            case TokenKind::PipeEqual:        return BinaryOp::BitwiseOrAssign;
            case TokenKind::CaretEqual:       return BinaryOp::BitwiseXorAssign;
            case TokenKind::LAngleLAngle:     return BinaryOp::ShiftLeft;
            case TokenKind::RAngleRAngle:     return BinaryOp::ShiftRight;
            case TokenKind::LAngleLAngleEqual: return BinaryOp::ShiftLeftAssign;
            case TokenKind::RAngleRAngleEqual: return BinaryOp::ShiftRightAssign;

            case TokenKind::Amp: return BinaryOp::BitwiseAnd;
            case TokenKind::Pipe: return BinaryOp::BitwiseOr;
            case TokenKind::Caret: return BinaryOp::BitwiseXor;

            default:                          return std::nullopt;
        }
    }

    bool isAssignment(const BinaryOp op)
    {
        switch (op)
        {
            case BinaryOp::Assign:
            case BinaryOp::AddAssign:
            case BinaryOp::BitwiseAndAssign:
            case BinaryOp::BitwiseOrAssign:
            case BinaryOp::BitwiseXorAssign:
            case BinaryOp::DivAssign:
            case BinaryOp::ModuloAssign:
            case BinaryOp::MulAssign:
            case BinaryOp::ShiftLeftAssign:
            case BinaryOp::ShiftRightAssign:
            case BinaryOp::SubAssign:
                return true;
            default:
                return false;
        }
    }

    BinaryOp withoutAssignment(const BinaryOp op)
    {
        switch (op)
        {
            case BinaryOp::BitwiseAndAssign:
                return BinaryOp::BitwiseAnd;
            case BinaryOp::BitwiseOrAssign:
                return BinaryOp::BitwiseOr;
            case BinaryOp::BitwiseXorAssign:
                return BinaryOp::BitwiseXor;
            case BinaryOp::ModuloAssign:
                return BinaryOp::Modulo;
            case BinaryOp::ShiftLeftAssign:
                return BinaryOp::ShiftLeft;
            case BinaryOp::ShiftRightAssign:
                return BinaryOp::ShiftRight;
            case BinaryOp::DivAssign:
                return BinaryOp::Divide;
            case BinaryOp::MulAssign:
                return BinaryOp::Multiply;
            case BinaryOp::AddAssign:
                return BinaryOp::Add;
            case BinaryOp::SubAssign:
                return BinaryOp::Subtract;
            default:
                return op;
        }
    }
}
