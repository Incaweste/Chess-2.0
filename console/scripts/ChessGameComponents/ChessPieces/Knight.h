#pragma once

#include "ChessPiece.h"

class Knight : public ChessPiece
{
public:
    constexpr Knight(const Key& constructorKey, bool isWhite)
    : ChessPiece{constructorKey, L'k', isWhite, 8}
    {
    }

private:
    void InitializePathsForMoves() override
    { 
        Move::Modifiers knightMoveModifiers = Move::Modifiers::MOVE_TO_EMPTY_CELL |  Move::Modifiers::MOVE_WITH_CAPTURING;
        _pathsForMoves[0].emplace_back(Vector2{-2, -1}, knightMoveModifiers);
        _pathsForMoves[1].emplace_back(Vector2{-2, 1}, knightMoveModifiers);
        _pathsForMoves[2].emplace_back(Vector2{-1, -2}, knightMoveModifiers);
        _pathsForMoves[3].emplace_back(Vector2{-1, 2}, knightMoveModifiers);
        _pathsForMoves[4].emplace_back(Vector2{1, -2}, knightMoveModifiers);
        _pathsForMoves[5].emplace_back(Vector2{1, 2}, knightMoveModifiers);
        _pathsForMoves[6].emplace_back(Vector2{2, -1}, knightMoveModifiers);
        _pathsForMoves[7].emplace_back(Vector2{2, 1}, knightMoveModifiers);
    }
};