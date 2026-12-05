#pragma once

#include <iostream>
#include <memory>
#include <numeric>
#include <ranges>
#include <vector>

#include "AllEdgeCells.h"
#include "BaseBoardCell.h"
#include "CellsConfiguration.h"
#include "ChessPiece.h"
#include "Console.h"
#include "ITextBlockManager.h"
#include "King.h"
#include "Move.h"
#include "Utilits.h"
#include "Vector2.h"

class BaseChessboard : public ITextBlockManager
{
public:
    struct IsCellAttacked
    {
        Vector2 cellPosition{};
        bool isAttacked = false;
    };
protected:
    using RGB = TextBlock::RGB;
    using Color = TextBlock::Color;
    using Line = TextBlock::Line;
    using Corners = std::array<CornerEdgeCell, 4>;

    struct ChessboardParts final
    {
        static inline constexpr wchar_t TOP_BORDER = L'\u2580';  
        static inline constexpr wchar_t BOTTOM_BORDER = L'\u2584';  
        static inline constexpr wchar_t RIGHT_BORDER = L'\u2590';  
        static inline constexpr wchar_t LEFT_BORDER = L'\u258C';  
        static inline constexpr wchar_t TOP_LEFT_CORNER = L'\u259B';  
        static inline constexpr wchar_t TOP_RIGHT_CORNER = L'\u259C';  
        static inline constexpr wchar_t BOTTOM_LEFT_CORNER = L'\u2599';  
        static inline constexpr wchar_t BOTTOM_RIGHT_CORNER = L'\u259F';

        ChessboardParts() = delete;
    };

    struct ChessboardEdges final
    {
        std::array<CornerEdgeCell, 4> corners;
        std::vector<HorizontalEdgeCell> topHorizontalEdge;
        std::vector<HorizontalEdgeCell> bottomHorizontalEdge;
        std::vector<VerticalEdgeCell> leftVerticalEdge;
        std::vector<VerticalEdgeCell> rightVerticalEdge;
        std::vector<EdgeConnector> topEdgeConnectors;
        std::vector<EdgeConnector> bottomEdgeConnectors;
    };

public:
    const std::size_t CHESSBOARD_SIZE;

private:
    const std::size_t CHESSBOARD_SQUARE;
    const Vector2 CHESSBOARD_SIZE_IN_CHARS;
    const std::size_t BOTTOM_EDGE_ROW_INDEX;
    const std::size_t LAST_INDEX_IN_EDGE;
    const RGB* _chessboardTextColor = &Color::WHITE;
    const RGB* _chessboardBGColor = &Color::GRAY;

	std::vector<BaseBoardCell> _cells;
    ChessboardEdges _edges;
    bool _isInverted = false;
    Move::MoveContext _lastMoveCtx{.boardOfMove = this};

    int _selectedCellIndex = -1;
    int _selectedMarkedPositionIndex = -1;
    std::vector<Move::AbsolutePosition> _positionsOfMarkedCells{};

    std::span<const std::shared_ptr<King>> _lastCheckedKingsTeam{};
public:
	constexpr explicit BaseChessboard(std::size_t chessboardSize);
    constexpr BaseChessboard(std::size_t chessboardSize, Corners corners);
    virtual ~BaseChessboard() = default;

    constexpr std::size_t GetChessboardSize() const noexcept;
    constexpr Vector2 GetSizeInChars() const noexcept override;
    constexpr void SetIsInverted(bool isInverted) noexcept;

    constexpr Vector2 CalculateCellPosition(std::size_t index) const noexcept;
    constexpr std::size_t CalculateCellIndex(Vector2 cellPosition) const noexcept; 

    inline void SetPieceOnCell(const std::shared_ptr<ChessPiece>& chessPiece, Vector2 position, bool isPlayerMove) noexcept;

    void SetSelectedCell(Vector2 position);
    void SetNextMarkedCell(Utilits::DeltaMove direction);
    void SetWhichCellsIsAttacked(
        std::span<IsCellAttacked> _cellsPositions, 
        bool byWhite, 
        const Move::MoveContext* trialMoveCtx = nullptr,
        bool stopWhenAttackWillBeFound = true
    ) const;

    inline void MovePieceOnAnotherCell(std::size_t fromCellIndex, Vector2 to, bool isPlayerMove);
    inline void MovePieceOnAnotherCell(Vector2 from, Vector2 to, bool isPlayerMove);

    [[nodiscard]] 
    bool CalculateAllowedMoves(std::span<const std::shared_ptr<King>> ownKingsTeam);
    void ClearAllowedMoves();

    [[nodiscard]] 
    bool ConfirmBothSelectedCells(std::span<const std::shared_ptr<King>> oppositeKingsTeam);

    TextBlock BuildTextBlock(const TextBlock::RGB* outsideTextColor, const TextBlock::RGB* outsideBGColor) const override;
private:
	constexpr void BuildChessboard();

    constexpr void SetEdgesSelection(Vector2 intersection, bool isSelected) noexcept;
    constexpr void SetEdgesSelection(std::size_t intersectionIndex, bool isSelected) noexcept;

    void SetCellSelection(std::size_t cellIndex, bool isSelected);
    void SetMarkAlongEntireVectorOfMarkedCells(bool isMarked);

    
    void AreKingsInDanger(
        std::vector<std::size_t>& kingIndices, 
        std::shared_ptr<const ChessPiece> movingPiece, 
        Move::MoveContext& lastMoveCtx,
        bool stopWhenAttackWillBeFound = true
    ) const;
    void AreKingsInDanger(
        std::vector<std::size_t>& kingIndices, 
        std::shared_ptr<const ChessPiece> movingPiece, 
        Move::AbsolutePosition to,
        bool stopWhenAttackWillBeFound = true
    ) const;
    std::vector<size_t> AreKingsInDanger(
        std::shared_ptr<const ChessPiece> movingPiece, 
        Move::MoveContext& lastMoveCtx,
        bool stopWhenAttackWillBeFound = true
    ) const;    
     std::vector<size_t> AreKingsInDanger(
        std::shared_ptr<const ChessPiece> movingPiece, 
        Move::AbsolutePosition to,
        bool stopWhenAttackWillBeFound = true
    ) const;

    bool IsItAnymate(std::vector<std::size_t>& kingIndices) const;
    
    void SortPositionsOfMarkedCells();

    TextBlock BuildHorizontalEdge(bool isTopEdge) const;
};

#include "BaseChessboard.inl"