#include "Move.h"

#include "BaseChessboard.h"

std::shared_ptr<const ChessPiece> Move::GetPieceInNextMove(const Move::MoveContext& trialMove, Vector2 piecePosition) noexcept
{
    if (trialMove.isTrialMove)
    {
        if (piecePosition == trialMove.to.destination)
            return trialMove.movedPiece.lock();

        if (
            piecePosition == trialMove.from ||
            (trialMove.to.capturablePiecePosition.has_value() && piecePosition == trialMove.to.capturablePiecePosition)
        )
            return {};
    }

    return trialMove.cellsOfBoardOfMove[trialMove.boardOfMove->CalculateCellIndex(piecePosition)].GetChessPiece();
} 