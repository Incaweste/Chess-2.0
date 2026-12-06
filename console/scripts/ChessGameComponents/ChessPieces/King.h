#pragma once

#include "BaseBoardCell.h"
#include "ChessPiece.h"
#include "Rook.h"

class King : public ChessPiece
{
private:
    bool _isCheckmated = false;
    bool _isStalemated = false;

public:
    constexpr King(const Key& constructorKey, bool isWhite)
    : ChessPiece{constructorKey, L'K', isWhite, 8}
    {
    }

    constexpr bool GetIsCheckmated() const noexcept
    {
        return _isCheckmated;
    } 

    constexpr bool GetIsStalemated() const noexcept
    {
        return _isStalemated;
    }

    std::vector<Move::AbsolutePosition> GetSpecificAbsolutePositions(const Move::MoveContext& ctx, SpecificPositionsQuery query) const override;

    void SetIsCheckmated(bool isCheckmated) noexcept
    {
        SetIsCapturable(false);
        _pieceColor = isCheckmated ? &Color::CAPTURING : GetDefaultPieceColor();

        _isCheckmated = isCheckmated;
    }      

    void SetIsStalemated(bool isStalemated) noexcept
    {
        if (!_isCapturable && !_isCheckmated)
        {
            _pieceColor = isStalemated ? &Color::GOT_STALEMATE : GetDefaultPieceColor();
            _isStalemated = isStalemated;
        }
        else if(!isStalemated)
            _isStalemated = false;
    }

    void CompleteSpecificMove(Move::AbsolutePosition move, const Move::MoveContext& ctx) override;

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