#include "BaseBoardCell.h"

#include "ChessPiece.h"

void BaseBoardCell::SetSelection(bool isSelected)
{
    bool useMark = _isMarked && !_piece.lock();
    bool selectBorder = isSelected && !useMark;

    BaseCell::SetSelection(selectBorder);

    selectBorder ? Blinkable::PushUpdatingBlinkable(this) : Blinkable::EraseUpdatingBlinkable(this);

    _mark.SetSelection(isSelected && useMark);
    _isSelected = isSelected;
}

void BaseBoardCell::SetMark(bool isMarked, std::span<std::weak_ptr<ChessPiece>> capturableChessPieces) noexcept
{
    auto realPiece = _piece.lock();
    if (realPiece != nullptr)
        realPiece->SetIsCapturable(isMarked);

    capturableChessPieces.empty() ? _mark.ClearCapturablePieces() : _mark.SetCapturablePieces(capturableChessPieces);

    _isMarked = isMarked;
    SetSelection(_isSelected);
}

TextBlock BaseBoardCell::BuildTextBlock(const TextBlock::RGB* outsideTextColor, const TextBlock::RGB* outsideBGColor) const
{
    TextBlock textBlock{HEIGHT, WIDTH, outsideTextColor, outsideBGColor, true};
    
    for (std::size_t i = 0; i < HEIGHT; ++i)
    {
        auto& curLine = textBlock[i];
        bool isSuccess = curLine.TrySetActiveColor(TextBlock::ColorTarget::TEXT, _cellColor);

        if (i == 0)
        {
            curLine += CellboardParts::TOP_LEFT_CORNER;
            curLine.AddChars(HORIZONTAL_WIDTH, CellboardParts::HORIZONTAL_BORDER);
            curLine += CellboardParts::TOP_RIGHT_CORNER;
        }
        else if (i == LAST_LINE)
        {
            curLine += CellboardParts::BOTTOM_LEFT_CORNER;
            curLine.AddChars(HORIZONTAL_WIDTH, CellboardParts::HORIZONTAL_BORDER);
            curLine += CellboardParts::BOTTOM_RIGHT_CORNER;
        }
        else
        {
            curLine += CellboardParts::VERTICAL_BORDER;
            curLine += L' ';
            
            auto piece = _piece.lock();
            if (piece != nullptr) 
            {
                piece->AddPiece(curLine);
            }
            else if (_isMarked)
                _mark.AddMark(curLine);
            else
                curLine += L' ';

            curLine += L' ';
            curLine += CellboardParts::VERTICAL_BORDER;
        }

        if (isSuccess)
            curLine.SetActiveColorToDefault(TextBlock::ColorTarget::TEXT);
    }
    return textBlock;
}

void BaseBoardCell::Update()
{
    BaseCell::SetSelection(GetIsShining());
}