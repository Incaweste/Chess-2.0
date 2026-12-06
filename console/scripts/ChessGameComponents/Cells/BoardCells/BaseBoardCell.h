#pragma once

#include <iostream>
#include <memory>
#include <vector>

#include "BaseCell.h"
#include "Blinkable.h"
#include "CellsConfiguration.h"
#include "Console.h"
#include "Mark.h"

class ChessPiece;

class BaseBoardCell : 
    public BaseCell<CellsConfiguration::BASE_WIDTH, CellsConfiguration::BASE_HEIGHT>, 
    public Blinkable
{
private:
    struct CellboardParts final
    {
        static constexpr wchar_t HORIZONTAL_BORDER = L'\u2500';
        static constexpr wchar_t VERTICAL_BORDER = L'\u2502';
        static constexpr wchar_t TOP_LEFT_CORNER = L'\u250C';
        static constexpr wchar_t TOP_RIGHT_CORNER = L'\u2510';
        static constexpr wchar_t BOTTOM_LEFT_CORNER = L'\u2514';
        static constexpr wchar_t BOTTOM_RIGHT_CORNER = L'\u2518';

        CellboardParts() = delete;
    };

private:
    static constexpr std::size_t LAST_LINE = HEIGHT - 1;
    static constexpr std::size_t HORIZONTAL_WIDTH = WIDTH - 2;
    bool _isSelected = false;
    
    std::weak_ptr<ChessPiece> _piece;

    bool _isMarked = false;
    Mark _mark{};

public:
    BaseBoardCell() = default;
    constexpr explicit BaseBoardCell(const RGB* cellColor) : BaseCell{cellColor}
    {
    } 
    inline BaseBoardCell(const RGB* cellColor, std::weak_ptr<ChessPiece> piece);

    inline std::shared_ptr<ChessPiece> GetChessPiece() const noexcept;
    inline void SetPieceOnCell(std::weak_ptr<ChessPiece> piece) noexcept;
    inline void RemovePieceFromCell() noexcept;

    void SetSelection(bool isSelected) override;
    void SetMark(bool isMakred, std::span<std::weak_ptr<ChessPiece>> capturableChessPieces = {}) noexcept;

    TextBlock BuildTextBlock(const TextBlock::RGB* outsideTextColor, const TextBlock::RGB* outsideBGColor) const override;

    void Update() override;
};

#include "BaseBoardCell.inl"