#pragma once

#include "ChessPiece.h"

class Queen : public ChessPiece
{
private:
    std::size_t _maxMoveLength = 8;
public:
    constexpr Queen(const Key& constructorKey, bool isWhite)
    : ChessPiece{constructorKey, L'Q', isWhite, 8}
    {
    }

private:
    void InitializePathsForMoves() override
    {
        Move::Modifiers queenMoveModifiers = Move::Modifiers::MOVE_TO_EMPTY_CELL |  Move::Modifiers::MOVE_WITH_CAPTURING;
        for (int i = 1; i <= 8; ++i)
        {
            _pathsForMoves[0].emplace_back(Vector2{-i, -i}, queenMoveModifiers);
            _pathsForMoves[1].emplace_back(Vector2{-i, 0}, queenMoveModifiers);
            _pathsForMoves[2].emplace_back(Vector2{-i, i}, queenMoveModifiers);
            _pathsForMoves[3].emplace_back(Vector2{0, -i}, queenMoveModifiers);
            _pathsForMoves[4].emplace_back(Vector2{0, i}, queenMoveModifiers);
            _pathsForMoves[5].emplace_back(Vector2{i, -i}, queenMoveModifiers);
            _pathsForMoves[6].emplace_back(Vector2{i, 0}, queenMoveModifiers);
            _pathsForMoves[7].emplace_back(Vector2{i, i}, queenMoveModifiers);
        }
    }
};