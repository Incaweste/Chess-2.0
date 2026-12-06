#pragma once

#include "BaseChessboard.h"
#include "ChessPiece.h"

class Pawn : public ChessPiece
{
private:
    int _teamFactor;
public:
    constexpr Pawn(const Key& constructorKey, bool isWhite) 
    : ChessPiece{constructorKey, L'P', isWhite, 3}, _teamFactor{isWhite ? -1 : 1}
    {
    }

    std::vector<Move::AbsolutePosition> GetSpecificAbsolutePositions(const Move::MoveContext& ctx, SpecificPositionsQuery query) const override
    {   
        if (ctx.wasItFirstMove && abs(ctx.from.row - ctx.to.destination.row) == 2)
        {
            auto movedPiece = ctx.movedPiece.lock();
            if (movedPiece != nullptr && movedPiece->GetIsWhite() != _isWhite)
            {
                Vector2 anotherPiecePosition = ctx.isTrialMove ? ctx.to.destination : ctx.from;
                if (_position.row == anotherPiecePosition.row && abs(_position.col - anotherPiecePosition.col) == 1)
                {
                    Vector2 targetPosition{anotherPiecePosition.row + _teamFactor, anotherPiecePosition.col};
                    if(ctx.isTrialMove && Move::GetPieceInNextMove(ctx, targetPosition) == nullptr)
                        return {
                            {targetPosition, anotherPiecePosition}
                        };
                }
            }
        }

        return {};
    }

protected:
    void InitializePathsForMoves() override
    {
        _pathsForMoves[0].emplace_back(Vector2{_teamFactor, -1}, Move::Modifiers::MOVE_WITH_CAPTURING);
        _pathsForMoves[1] = {
            {Vector2{_teamFactor, 0}, Move::Modifiers::MOVE_TO_EMPTY_CELL}, 
            {Vector2{2 * _teamFactor, 0}, Move::Modifiers::MOVE_TO_EMPTY_CELL | Move::Modifiers::CAN_BE_FIRST_ONLY}
        };
        _pathsForMoves[2].emplace_back(Vector2{_teamFactor, 1}, Move::Modifiers::MOVE_WITH_CAPTURING);
    }
};