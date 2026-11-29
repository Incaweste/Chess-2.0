#pragma once

#include "ChessPiece.h"

class Rook : public ChessPiece
{
public:
    constexpr Rook(const Key& constructorKey, bool isWhite)
    : ChessPiece{constructorKey, L'R', isWhite, 4}
    {
    }

protected:
    void InitializePathsForMoves() override
    {
        Move::Modifiers rookMoveModifiers = Move::Modifiers::MOVE_TO_EMPTY_CELL |  Move::Modifiers::MOVE_WITH_CAPTURING;
        for (int i = 1; i <= 8; ++i)
        {
            _pathsForMoves[0].emplace_back(Vector2{-i, 0}, rookMoveModifiers);
            _pathsForMoves[1].emplace_back(Vector2{0, -i}, rookMoveModifiers);
            _pathsForMoves[2].emplace_back(Vector2{0, i}, rookMoveModifiers);
            _pathsForMoves[3].emplace_back(Vector2{i, 0}, rookMoveModifiers);
        }
    }
};