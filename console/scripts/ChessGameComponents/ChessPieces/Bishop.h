#pragma once

#include "ChessPiece.h"

class Bishop : public ChessPiece
{
public:
    constexpr Bishop(const Key& constructorKey, bool isWhite)
    : ChessPiece{constructorKey,  L'B', isWhite, 4}
    {
    }
    
private:
    void InitializePathsForMoves() override
    {
        Move::Modifiers bishopMoveModifiers = Move::Modifiers::MOVE_TO_EMPTY_CELL |  Move::Modifiers::MOVE_WITH_CAPTURING;
        for (int i = 1; i <= 8; ++i)
        {
            _pathsForMoves[0].emplace_back(Vector2{-i, -i}, bishopMoveModifiers);
            _pathsForMoves[1].emplace_back(Vector2{-i, i}, bishopMoveModifiers);
            _pathsForMoves[2].emplace_back(Vector2{i, -i}, bishopMoveModifiers);
            _pathsForMoves[3].emplace_back(Vector2{i, i}, bishopMoveModifiers);
        }
    }
};