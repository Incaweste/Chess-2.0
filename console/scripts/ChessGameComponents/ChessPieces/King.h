#pragma once

#include "ChessPiece.h"

class King : public ChessPiece
{
public:
    constexpr King(const Key& constructorKey, bool isWhite)
    : ChessPiece{constructorKey, L'K', isWhite, 8}
    {
    }

private:
    void InitializePathsForMoves() override
    {
        Move::Modifiers kingMoveModifiers = Move::Modifiers::MOVE_TO_EMPTY_CELL |  Move::Modifiers::MOVE_WITH_CAPTURING;
        _pathsForMoves[0].emplace_back(Vector2{-1, -1}, kingMoveModifiers);
        _pathsForMoves[1].emplace_back(Vector2{-1, 0}, kingMoveModifiers);
        _pathsForMoves[2].emplace_back(Vector2{-1, 1}, kingMoveModifiers);
        _pathsForMoves[3].emplace_back(Vector2{0, -1}, kingMoveModifiers);
        _pathsForMoves[4].emplace_back(Vector2{0, 1}, kingMoveModifiers);
        _pathsForMoves[5].emplace_back(Vector2{1, -1}, kingMoveModifiers);
        _pathsForMoves[6].emplace_back(Vector2{1, 0}, kingMoveModifiers);
        _pathsForMoves[7].emplace_back(Vector2{1, 1}, kingMoveModifiers);
    }
};