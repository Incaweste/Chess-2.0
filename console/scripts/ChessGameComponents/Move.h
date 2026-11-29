#pragma once

#include <span>

#include "Vector2.h"

class BaseChessboard;
class BaseBoardCell;
class ChessPiece;

namespace Move
{
    enum class Modifiers : std::size_t
    {
        MOVE_TO_EMPTY_CELL = 1ull << 0,
        MOVE_WITH_CAPTURING = 1ull << 1,
        CAN_BE_FIRST_ONLY = 1ull << 2,
        CONTINUE_DESPITE_FLAGS = 1ull << 3,
        CONTINUE_DESPITE_PIECES = 1ull << 4,
        CONTINUE_DESPITE_BORDERS = 1ull << 5
    };

    constexpr Modifiers operator|(
        Modifiers first, 
        Modifiers second
    ) noexcept
    {
        return static_cast<Modifiers>(
            static_cast<std::size_t>(first) | static_cast<std::size_t>(second)
        );
    }

    constexpr Modifiers operator&(
        Modifiers first, 
        Modifiers second
    ) noexcept
    {
        return static_cast<Modifiers>(
            static_cast<std::size_t>(first) & static_cast<std::size_t>(second)
        );
    }
    struct RelativePosition
    {
    private:
        Vector2 _position{0, 0};
        Modifiers _moveModifiers = Modifiers::MOVE_TO_EMPTY_CELL;

    public:
        RelativePosition() noexcept = default;

        constexpr RelativePosition(Vector2 position, Modifiers moveModifiers) noexcept : 
            _position{position}, _moveModifiers{moveModifiers}
        {
        }

        constexpr Vector2 GetPosition() const noexcept
        {
            return _position;
        }

        constexpr void SetPosition(Vector2 position) noexcept
        {
            _position = position;
        }

        constexpr void SetMoveModifiers(Modifiers moveModifiers) noexcept
        {
            _moveModifiers = moveModifiers;
        }

        constexpr bool HasModifiers(Modifiers requiredModifiers) const noexcept
        {
            return (_moveModifiers & requiredModifiers) == requiredModifiers;
        }
    };

    struct AbsolutePosition
    {
    public:
        Vector2 destination = {0, 0};
        std::optional<Vector2> capturablePiecePosition = std::nullopt;
    };
    
    struct LastMoveContext
    {
        BaseChessboard* boardOfMove{};
        std::span<const BaseBoardCell> cellsOfBoardOfMove{};
        std::weak_ptr<ChessPiece> lastMovedPiece{};
        bool wasItFirstMove = false;
    };
}