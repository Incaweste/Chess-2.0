#include "King.h"

#include "BaseChessboard.h"

std::vector<Move::AbsolutePosition> King::GetSpecificAbsolutePositions(const Move::MoveContext& ctx, SpecificPositionsQuery query) const
{
    if(query == SpecificPositionsQuery::ATTACK || _hadFirstMove || _isCapturable)
        return {};

    auto rooksView = ctx.cellsOfBoardOfMove | std::views::transform([](const BaseBoardCell& el){
        return el.GetChessPiece();
    }) | std::views::filter([this](const auto& el){
        if (el != nullptr && !el->GetHadFirstMove() && el->GetIsWhite() == _isWhite && dynamic_cast<const Rook*>(el.get()) != nullptr)
        {
            Vector2 elPos = el->GetPosition();
            Vector2 delta{abs(_position.row - elPos.row),  abs(_position.col - elPos.col)};
            return delta.row == 0 && delta.col >= 3 ||
                delta.col == 0 && delta.row >= 3 ||
                delta.row == delta.col && delta.row >= 3;
        }
        else
            return false;
    });

    std::vector<Move::AbsolutePosition> specificPositions{};
    for (const auto& rook : rooksView)
    {
        Vector2 rookPosition = rook->GetPosition();
        Vector2 step = (rookPosition - _position).Normalize();

        bool isPathGood = true;
        for (Vector2 cell = _position + step; cell != rookPosition; cell += step)
        {
            if (ctx.cellsOfBoardOfMove[ctx.boardOfMove->CalculateCellIndex(cell)].GetChessPiece() != nullptr)
            {
                isPathGood = false;
                break;
            }
        }

        std::vector<BaseChessboard::IsCellAttacked> isCellsAttacked = {{_position}, {_position + step}, {_position + 2 * step}};

        ctx.boardOfMove->SetWhichCellsIsAttacked(isCellsAttacked, !_isWhite);

        for (const auto& isCellAttacked : isCellsAttacked)
        {
            if (isCellAttacked.isAttacked)
            {
                isPathGood = false;
                break;
            }
        }

        if (isPathGood)
            specificPositions.push_back({.destination = _position + 2 * step, .doesMustBeProceedWithPiece = true});
    }

    return specificPositions;
}

void King::CompleteSpecificMove(Move::AbsolutePosition move, const Move::MoveContext& ctx)
{
    Vector2 rookPos = _position;
    Vector2 step = (move.destination - _position).Normalize();
    std::shared_ptr<ChessPiece> rook{};
    while((rook = ctx.cellsOfBoardOfMove[ctx.boardOfMove->CalculateCellIndex(rookPos += step)].GetChessPiece()) == nullptr &&
        dynamic_cast<const Rook*>(rook.get()) == nullptr)
    {
        if (
            rookPos.row < 0 || 
            rookPos.col < 0 || 
            rookPos.row >= ctx.boardOfMove->CHESSBOARD_SIZE || 
            rookPos.col >= ctx.boardOfMove->CHESSBOARD_SIZE
        )
            return;
    }

    ctx.boardOfMove->MovePieceOnAnotherCell(_position, move.destination, true);
    ctx.boardOfMove->MovePieceOnAnotherCell(rookPos, _position - step, true);
}