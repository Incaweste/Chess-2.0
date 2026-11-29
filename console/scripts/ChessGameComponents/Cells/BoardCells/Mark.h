#pragma once

#include <memory>
#include <vector>

#include "Blinkable.h"
#include "ChessPiece.h"
#include "TextBlock.h"

class Mark : public Blinkable
{
private:
    static constexpr wchar_t MARK = L'*';
    bool _isSelected = false;
    bool _isCapturable = false;

    std::vector<std::weak_ptr<ChessPiece>> _capturableChessPieces{};
public:
    constexpr void SetCapturablePieces(std::span<std::weak_ptr<ChessPiece>>& capturableChessPieces)
    {
        _isCapturable = true;
        _capturableChessPieces.assign(std::move_iterator(capturableChessPieces.begin()), std::move_iterator(capturableChessPieces.end()));
    }

    void SetIsCapturableForPieces(bool isCapturable)
    {
        std::erase_if(_capturableChessPieces, [](const auto& wp) {
                return wp.expired();
            });

        for (const auto& el : _capturableChessPieces)
            el.lock()->SetIsCapturable(isCapturable); 
    }

    void SetSelection(bool isSelected)
    {
        if (_isCapturable)
        {
            isSelected ? Blinkable::PushUpdatingBlinkable(this) : Blinkable::EraseUpdatingBlinkable(this);

            SetIsCapturableForPieces(isSelected);

            if(_capturableChessPieces.empty())
                _isCapturable = false;
        }

        _isSelected = isSelected;
    }

    void ClearCapturablePieces() noexcept
    {
        _isCapturable = false;
        SetIsCapturableForPieces(false);
        _capturableChessPieces.clear();
    }

    void AddMark(TextBlock::Line& line) const
    {
        bool isColorSetted = false;
        const TextBlock::RGB* curOutsideColor{}; 
        if (_isSelected || _isCapturable)
        {
            curOutsideColor = line.GetActiveColor(TextBlock::ColorTarget::TEXT);
            isColorSetted = line.TrySetActiveColor(
                TextBlock::ColorTarget::TEXT, 
                _isSelected ? &TextBlock::Color::SELECTION : &TextBlock::Color::CAPTURING
            );
        }
        
        line += MARK;

        if(isColorSetted)
            line.TrySetActiveColor(TextBlock::ColorTarget::TEXT, curOutsideColor);
    } 

    void Update() override
    {
        _isSelected = !_isSelected;
    }
};