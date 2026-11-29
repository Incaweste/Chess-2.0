#include "BaseChessboard.h"

void BaseChessboard::SetSelectedCell(Vector2 position)
{
	SetCellSelection(_selectedCellIndex, false);
	if (position.row < CHESSBOARD_SIZE && position.col < CHESSBOARD_SIZE)
	{
		std::size_t index = CalculateCellIndex(position);
		SetCellSelection(index, true);
		_selectedCellIndex = index;
	}
	else
		_selectedCellIndex = -1;
}

void BaseChessboard::SetNextMarkedCell(Utilits::DeltaMove direction)
{
	if(_selectedMarkedPositionIndex < 0)
		return;

	int nextMarkedIndex = Utilits::FindNextPositionIndex<Move::AbsolutePosition>(
		_positionsOfMarkedCells, 
		_positionsOfMarkedCells[_selectedMarkedPositionIndex].destination, 
		CHESSBOARD_SIZE,
		direction,
		_isInverted,
		[](const auto& el){
			return el.destination;
		}
	);

	if (nextMarkedIndex >= 0)
	{
		SetCellSelection(CalculateCellIndex(_positionsOfMarkedCells[_selectedMarkedPositionIndex].destination), false);

		_selectedMarkedPositionIndex = nextMarkedIndex;
		SetCellSelection(CalculateCellIndex(_positionsOfMarkedCells[_selectedMarkedPositionIndex].destination), true);
	}
}

#define CONTINUE_OR_BREAK_IF(flagsForContinue)		\
	if(el.HasModifiers((flagsForContinue)))			\
		continue;									\
	else											\
		break

bool BaseChessboard::CalculateAllowedMoves()
{
	if (_positionsOfMarkedCells.size() > 0)
		ClearAllowedMoves();

	if (_selectedCellIndex < 0)
		return false;

	std::shared_ptr<ChessPiece> selectedChessPiece = _cells[_selectedCellIndex].GetChessPiece();
	if (selectedChessPiece == nullptr)
		return false;

	bool hadFirstMove = selectedChessPiece->GetHadFirstMove();
	bool isWhite = selectedChessPiece->GetIsWhite();

	std::size_t countOfFullPaths = selectedChessPiece->GetCountOfFullPaths();
	Vector2 anchoredPosition = CalculateCellPosition(_selectedCellIndex);
	std::span<const Move::RelativePosition> _fullPathForMove;
	for (int i = 0; i < countOfFullPaths; ++i)
	{
		_fullPathForMove = selectedChessPiece->GetFullPathForMove(i);
		for (const auto& el : _fullPathForMove)
		{
			Vector2 elPosition = anchoredPosition + el.GetPosition();
			if (!(elPosition.row >= 0 && elPosition.col >= 0 && elPosition.row < CHESSBOARD_SIZE && elPosition.col < CHESSBOARD_SIZE))
				CONTINUE_OR_BREAK_IF(Move::Modifiers::CONTINUE_DESPITE_BORDERS);
			
			if (el.HasModifiers(Move::Modifiers::CAN_BE_FIRST_ONLY) && hadFirstMove)
				CONTINUE_OR_BREAK_IF(Move::Modifiers::CONTINUE_DESPITE_FLAGS);
			std::shared_ptr<ChessPiece> potentOppositePiece = _cells[CalculateCellIndex(elPosition)].GetChessPiece();

			if (potentOppositePiece != nullptr)
			{
				if (
					el.HasModifiers(Move::Modifiers::MOVE_WITH_CAPTURING) && 
					potentOppositePiece->GetIsWhite() != isWhite
				)
					_positionsOfMarkedCells.emplace_back(elPosition, elPosition);

				CONTINUE_OR_BREAK_IF(Move::Modifiers::CONTINUE_DESPITE_PIECES);
			}
			else if (el.HasModifiers(Move::Modifiers::MOVE_TO_EMPTY_CELL))
				_positionsOfMarkedCells.emplace_back(elPosition);
			else
			{
				CONTINUE_OR_BREAK_IF(Move::Modifiers::CONTINUE_DESPITE_FLAGS);
			}
		}
	}

	auto specificPositions = selectedChessPiece->GetSpecificAbsolutePositions(_lastMoveCtx);
	_positionsOfMarkedCells.insert(
		_positionsOfMarkedCells.end(), 
		std::move_iterator(specificPositions.begin()), 
		std::move_iterator(specificPositions.end())
	);
	
	if (_positionsOfMarkedCells.size() > 0)
	{
		SortPositionsOfMarkedCells();
		SetMarkAlongEntireVectorOfMarkedCells(true);
		return true;
	}
	else 
		return false;
}

#undef CONTINUE_OR_BREAK_IF

void BaseChessboard::ClearAllowedMoves()
{
	SetMarkAlongEntireVectorOfMarkedCells(false);
	_positionsOfMarkedCells.clear();
}

bool BaseChessboard::ConfirmBothSelectedCells()
{
	if (_selectedCellIndex < 0 || _selectedMarkedPositionIndex < 0)
		return false;

	
	auto movingPiece = _cells[_selectedCellIndex].GetChessPiece();
	if (movingPiece != nullptr)
	{
		auto& erasingPiecePosition = _positionsOfMarkedCells[_selectedMarkedPositionIndex].capturablePiecePosition;

		if (erasingPiecePosition.has_value())
		{
			auto erasingPiece = _cells[CalculateCellIndex((*erasingPiecePosition))].GetChessPiece();
			if (erasingPiece != nullptr)
			{
				if (erasingPiece->GetIsWhite() != movingPiece->GetIsWhite())
					erasingPiece->SetErasureMark();
				else
					return false;
			}
		}

		_cells[_selectedCellIndex].RemovePieceFromCell();
		_lastMoveCtx.lastMovedPiece = movingPiece;
		_lastMoveCtx.wasItFirstMove = !movingPiece->GetHadFirstMove();
		
		SetPieceOnCell(movingPiece, _positionsOfMarkedCells[_selectedMarkedPositionIndex].destination, true);
		ClearAllowedMoves();
		SetSelectedCell(movingPiece->GetPosition());
		return true;
	}

	return false;
}

TextBlock BaseChessboard::BuildTextBlock(const TextBlock::RGB* outsideTextColor, const TextBlock::RGB* outsideBGColor) const
{
	TextBlock boardTextBlock{
		static_cast<std::size_t>(CHESSBOARD_SIZE_IN_CHARS.row),
		static_cast<std::size_t>(CHESSBOARD_SIZE_IN_CHARS.col),
		_chessboardTextColor, 
		_chessboardBGColor,
		false
	};

	boardTextBlock.MergeWithTextBlock(BuildHorizontalEdge(true));

	std::size_t cellsCount =  _cells.size();
	auto cellsView = std::views::iota(0ull, cellsCount) | 
		std::views::transform([this, lastCellsIndex = cellsCount - 1](std::size_t i) -> const BaseBoardCell& {
		return  _cells[_isInverted ? lastCellsIndex - i : i];
	});

	for (std::size_t edgeIndex, i = 0; i < CHESSBOARD_SIZE; ++i)
	{
		edgeIndex = _isInverted ? LAST_INDEX_IN_EDGE - i : i;
		std::size_t startIndexForSubTextBlock = CellsConfiguration::HORIZONTAL_EDGE_HEIGHT + i * CellsConfiguration::BASE_HEIGHT;
		boardTextBlock.MergeWithTextBlock(
				_edges.leftVerticalEdge[edgeIndex].BuildTextBlock(_chessboardTextColor, _chessboardBGColor),
				startIndexForSubTextBlock
			);
		
		std::size_t rowOffset = i * CHESSBOARD_SIZE;
		for (std::size_t j = 0; j < CHESSBOARD_SIZE; ++j)
			{
				boardTextBlock.AddCharsForSeveralLines(startIndexForSubTextBlock, CellsConfiguration::BASE_HEIGHT);
				boardTextBlock.MergeWithTextBlock(
					cellsView[rowOffset + j].BuildTextBlock(_chessboardTextColor, _chessboardBGColor),
					startIndexForSubTextBlock
				);
			}

		boardTextBlock.AddCharsForSeveralLines(startIndexForSubTextBlock, CellsConfiguration::BASE_HEIGHT);
		boardTextBlock.MergeWithTextBlock(
				_edges.rightVerticalEdge[edgeIndex].BuildTextBlock(_chessboardTextColor, _chessboardBGColor),
				startIndexForSubTextBlock
			);
	}
	
	boardTextBlock.MergeWithTextBlock(BuildHorizontalEdge(false), BOTTOM_EDGE_ROW_INDEX);

	if (outsideTextColor != nullptr)
		boardTextBlock.SetActiveColorForAllLines(TextBlock::ColorTarget::TEXT, outsideTextColor);

	if (outsideBGColor != nullptr)
		boardTextBlock.SetActiveColorForAllLines(TextBlock::ColorTarget::BACKGROUND, outsideBGColor);

	return boardTextBlock;
}

void BaseChessboard::SetCellSelection(std::size_t cellIndex, bool isSelected)
{
	if (cellIndex < CHESSBOARD_SQUARE)
	{
		Vector2 position = CalculateCellPosition(cellIndex);
		_cells[cellIndex].SetSelection(isSelected);
		SetEdgesSelection(position, isSelected);
	}
}

void BaseChessboard::SetMarkAlongEntireVectorOfMarkedCells(bool isMarked)
{
	for (const auto& el : _positionsOfMarkedCells)
	{
		if (isMarked && el.capturablePiecePosition.has_value() && *el.capturablePiecePosition != el.destination)
		{
			std::weak_ptr<ChessPiece> cp = _cells[CalculateCellIndex(*el.capturablePiecePosition)].GetChessPiece();
			_cells[CalculateCellIndex(el.destination)].SetMark(
				isMarked, 
				{&cp, 1}
			);
		}
		else
			_cells[CalculateCellIndex(el.destination)].SetMark(isMarked); 
	}


	if (!isMarked)
	{
		if (_selectedMarkedPositionIndex >= 0)
		{
			SetCellSelection(CalculateCellIndex(_positionsOfMarkedCells[_selectedMarkedPositionIndex].destination), false);
			_selectedMarkedPositionIndex = -1;
			SetEdgesSelection(_selectedCellIndex, true);
		}
		return;
	}

	_selectedMarkedPositionIndex = Utilits::FindNextPositionIndex<Move::AbsolutePosition>(
		_positionsOfMarkedCells, 
		CalculateCellPosition(_selectedCellIndex), 
		CHESSBOARD_SIZE,
		Utilits::DeltaMove::UP, 
		_isInverted,
		[](const Move::AbsolutePosition& el){
			return el.destination;
		}
	);

		
	if (_selectedMarkedPositionIndex >= 0)
	{
		SetEdgesSelection(_selectedCellIndex, false);
		SetCellSelection(CalculateCellIndex(_positionsOfMarkedCells[_selectedMarkedPositionIndex].destination), true);
	}
}

void BaseChessboard::SortPositionsOfMarkedCells()
{
	std::ranges::sort(_positionsOfMarkedCells, {}, [](const auto& el){
		return std::tie(el.destination.row, el.destination.col);
	});
}

TextBlock BaseChessboard::BuildHorizontalEdge(bool isTopEdge) const
{
	const CornerEdgeCell* leftCorner;
	const CornerEdgeCell* rightCorner;
	const std::vector<HorizontalEdgeCell>* horizontalEdge;
	const std::vector<EdgeConnector>* connectors;

	if(isTopEdge)
	{
		leftCorner = &_edges.corners[0];
		rightCorner = &_edges.corners[1];
		horizontalEdge = &_edges.topHorizontalEdge;
		connectors = &_edges.topEdgeConnectors;
	}
	else
	{
		leftCorner = &_edges.corners[2];
		rightCorner = &_edges.corners[3];
		horizontalEdge = &_edges.bottomHorizontalEdge;
		connectors = &_edges.bottomEdgeConnectors;
	}

	TextBlock textBlock{
		CellsConfiguration::HORIZONTAL_EDGE_HEIGHT, 
		2 * CellsConfiguration::VERTICAL_EDGE_WIDTH + CHESSBOARD_SIZE * CellsConfiguration::BASE_WIDTH,  
		_chessboardTextColor, 
		_chessboardBGColor, 
		true};
	textBlock.MergeWithTextBlock(leftCorner->BuildTextBlock(_chessboardTextColor, _chessboardBGColor));

	for (std::size_t edgeIndex, connectorIndex, i = 0; i < CHESSBOARD_SIZE; ++i)
	{
		if (_isInverted)
		{
			connectorIndex = CHESSBOARD_SIZE - i;
			edgeIndex = connectorIndex - 1;
		}
		else
			connectorIndex = edgeIndex = i;

		textBlock.MergeWithTextBlock((*connectors)[connectorIndex].BuildTextBlock(_chessboardTextColor, _chessboardBGColor));
		textBlock.MergeWithTextBlock((*horizontalEdge)[edgeIndex].BuildTextBlock(_chessboardTextColor, _chessboardBGColor));
	}

	textBlock.MergeWithTextBlock((*connectors)[_isInverted ? 0 : CHESSBOARD_SIZE].BuildTextBlock(_chessboardTextColor, _chessboardBGColor));
	
	textBlock.MergeWithTextBlock(rightCorner->BuildTextBlock(_chessboardTextColor, _chessboardBGColor));

	return textBlock;
}