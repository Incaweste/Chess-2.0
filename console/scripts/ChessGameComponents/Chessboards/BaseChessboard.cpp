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

void BaseChessboard::ClearAllowedMoves()
{
	SetMarkAlongEntireVectorOfMarkedCells(false);
	_positionsOfMarkedCells.clear();
}

bool BaseChessboard::ConfirmBothSelectedCells(std::span<const std::shared_ptr<King>> oppositeKingsTeam)
{
	if (_selectedCellIndex < 0 || _selectedMarkedPositionIndex < 0)
		return false;

	
	auto movingPiece = _cells[_selectedCellIndex].GetChessPiece();
	if (movingPiece != nullptr)
	{
		for(auto& king : _lastCheckedKingsTeam)
			king->SetIsCapturable(false);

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

		Move::MoveContext newLastMoveContext = 
		{
			.boardOfMove = _lastMoveCtx.boardOfMove,
			.cellsOfBoardOfMove = _lastMoveCtx.cellsOfBoardOfMove,
			.movedPiece = movingPiece,
			.from = movingPiece->GetPosition(),
			.to = _positionsOfMarkedCells[_selectedMarkedPositionIndex],
			.wasItFirstMove = !movingPiece->GetHadFirstMove()
		};

		auto& absoluteDestination = _positionsOfMarkedCells[_selectedMarkedPositionIndex];
		absoluteDestination.doesMustBeProceedWithPiece ? 
			movingPiece->CompleteSpecificMove(absoluteDestination, _lastMoveCtx) :
			MovePieceOnAnotherCell(_selectedCellIndex, absoluteDestination.destination, true);
		ClearAllowedMoves();
		SetSelectedCell(movingPiece->GetPosition());
		
		_lastMoveCtx = newLastMoveContext;

		_lastCheckedKingsTeam = std::move(oppositeKingsTeam);

		auto attackedKingsIndices = AreKingsInDanger(movingPiece, _lastMoveCtx, false);
		std::size_t attackedKingsIndicesCount = attackedKingsIndices.size();

		bool isItCheckmate = false;
		if (attackedKingsIndicesCount > 0)
		{
			isItCheckmate = IsItAnymate(attackedKingsIndices);
			if (isItCheckmate)
				for(std::size_t attackedKingIndex : attackedKingsIndices)
					_lastCheckedKingsTeam[attackedKingIndex]->SetIsCheckmated(true);
			else
				for (std::size_t attackedKingIndex : attackedKingsIndices)
					_lastCheckedKingsTeam[attackedKingIndex]->SetIsCapturable(true);
		}

		if (attackedKingsIndicesCount == 0 || attackedKingsIndicesCount > 0 && isItCheckmate)
		{
			std::vector<std::size_t> notAttackedKingsIndices(_lastCheckedKingsTeam.size());
			std::iota(notAttackedKingsIndices.begin(), notAttackedKingsIndices.end(), 0ull);
			std::erase_if(notAttackedKingsIndices, [&attackedKingsIndices](std::size_t index){
				return std::binary_search(attackedKingsIndices.begin(), attackedKingsIndices.end(), index);
			});

			if (IsItAnymate(notAttackedKingsIndices))
				for (std::size_t notAttackedKingIndex : notAttackedKingsIndices)
					_lastCheckedKingsTeam[notAttackedKingIndex]->SetIsStalemated(true);
		}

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

void BaseChessboard::AreKingsInDanger(
	std::vector<std::size_t>& kingIndices, 
	std::shared_ptr<const ChessPiece> movingPiece, 
	Move::MoveContext& lastMoveCtx,
	bool stopWhenAttackWillBeFound
) const
{
	if (movingPiece == nullptr)
	{
		kingIndices.clear();
		return;
	}

	std::erase_if(kingIndices, [allKingsCount = _lastCheckedKingsTeam.size()](std::size_t el){
		return el >= allKingsCount;
	});

	std::size_t kingsCount = kingIndices.size();
	std::vector<IsCellAttacked> isKingsAttacked;
	isKingsAttacked.reserve(kingsCount);

	for (std::size_t kingIndex : kingIndices)
			isKingsAttacked.push_back({.cellPosition = _lastCheckedKingsTeam[kingIndex].get() == movingPiece.get() ? 
				lastMoveCtx.to.destination : 
				_lastCheckedKingsTeam[kingIndex]->GetPosition()});

	if(isKingsAttacked.empty())
	{
		kingIndices.clear();
		return;
	}

	bool isMovingPieceWhite = movingPiece->GetIsWhite();
	bool attackedByWhite = isMovingPieceWhite == _lastCheckedKingsTeam[0]->GetIsWhite() ? !isMovingPieceWhite : isMovingPieceWhite;
	SetWhichCellsIsAttacked(isKingsAttacked, attackedByWhite, &lastMoveCtx, stopWhenAttackWillBeFound);
	std::size_t attackedKingsCount = 0;

	for(std::size_t i = 0; i < kingsCount; ++i)
	{
		if(isKingsAttacked[i].isAttacked)
		{
			kingIndices[attackedKingsCount++] = kingIndices[i];
			if (stopWhenAttackWillBeFound)
				break;
		}
	}
	kingIndices.resize(attackedKingsCount);
}

void BaseChessboard::AreKingsInDanger(
        std::vector<std::size_t>& kingIndices,
        std::shared_ptr<const ChessPiece> movingPiece, 
        Move::AbsolutePosition to,
		bool stopWhenAttackWillBeFound
    ) const 
{
	Move::MoveContext trialMoveCtx{
		.boardOfMove = _lastMoveCtx.boardOfMove, 
		.cellsOfBoardOfMove = _lastMoveCtx.cellsOfBoardOfMove, 
		.movedPiece = movingPiece,
		.from = movingPiece->GetPosition(),
		.to = to,
		.wasItFirstMove = !movingPiece->GetHadFirstMove(),
		.isTrialMove = true
	};

	AreKingsInDanger(kingIndices, movingPiece, trialMoveCtx, stopWhenAttackWillBeFound);
}

 std::vector<size_t> BaseChessboard::AreKingsInDanger(
	std::shared_ptr<const ChessPiece> movingPiece, 
	Move::MoveContext& lastMoveCtx,
	bool stopWhenAttackWillBeFound
) const
{
	std::vector<std::size_t> kingIndices(_lastCheckedKingsTeam.size());
	std::iota(kingIndices.begin(), kingIndices.end(), 0ull);

	AreKingsInDanger(kingIndices, movingPiece, lastMoveCtx, stopWhenAttackWillBeFound);
	return kingIndices;
}

 std::vector<size_t> BaseChessboard::AreKingsInDanger(
	std::shared_ptr<const ChessPiece> movingPiece, 
	Move::AbsolutePosition to,
	bool stopWhenAttackWillBeFound
) const
{
	std::vector<std::size_t> kingIndices(_lastCheckedKingsTeam.size());
	std::iota(kingIndices.begin(), kingIndices.end(), 0ull);

	AreKingsInDanger(kingIndices, movingPiece, to, stopWhenAttackWillBeFound);
	return kingIndices;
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

#define CONTINUE_OR_BREAK_IF(relativePos, flagsForContinue)\
	if((relativePos).HasModifiers((flagsForContinue)))\
		continue;\
	else\
		break

#define INITIAL_CON_FOR_POS(checkingPosition, checkingRelativePos, hadPieceFirstMove)\
	if (\
		(checkingPosition).row < 0 || (checkingPosition).col < 0 ||\
		(checkingPosition).row >= CHESSBOARD_SIZE || (checkingPosition).col >= CHESSBOARD_SIZE\
	)\
		CONTINUE_OR_BREAK_IF((checkingRelativePos), Move::Modifiers::CONTINUE_DESPITE_BORDERS);\
	if ((checkingRelativePos).HasModifiers(Move::Modifiers::CAN_BE_FIRST_ONLY) && (hadPieceFirstMove))\
		CONTINUE_OR_BREAK_IF((checkingRelativePos), Move::Modifiers::CONTINUE_DESPITE_FLAGS)

bool BaseChessboard::CalculateAllowedMoves(std::span<const std::shared_ptr<King>> ownKingsTeam)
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

	_lastCheckedKingsTeam = std::move(ownKingsTeam);

	std::size_t countOfFullPaths = selectedChessPiece->GetCountOfFullPaths();
	Vector2 anchoredPosition = CalculateCellPosition(_selectedCellIndex);
	std::span<const Move::RelativePosition> fullPathForMove;
	for (std::size_t i = 0; i < countOfFullPaths; ++i)
	{
		for (const auto& el : selectedChessPiece->GetFullPathForMove(i))
		{
			Vector2 elPosition = anchoredPosition + el.GetPosition();
			INITIAL_CON_FOR_POS(elPosition, el, hadFirstMove);

			if (AreKingsInDanger(selectedChessPiece, {elPosition, elPosition}).size() > 0)
				continue;

			std::shared_ptr<ChessPiece> potentOppositePiece = _cells[CalculateCellIndex(elPosition)].GetChessPiece();
			if (potentOppositePiece != nullptr)
			{
				if (
					el.HasModifiers(Move::Modifiers::MOVE_WITH_CAPTURING) && 
					potentOppositePiece->GetIsWhite() != isWhite
				)
					_positionsOfMarkedCells.emplace_back(elPosition, elPosition);

				CONTINUE_OR_BREAK_IF(el, Move::Modifiers::CONTINUE_DESPITE_PIECES);
			}
			else if (el.HasModifiers(Move::Modifiers::MOVE_TO_EMPTY_CELL))
				_positionsOfMarkedCells.emplace_back(elPosition);
			else
			{
				CONTINUE_OR_BREAK_IF(el, Move::Modifiers::CONTINUE_DESPITE_FLAGS);
			}
		}
	}

	auto specificPositions = selectedChessPiece->GetSpecificAbsolutePositions(_lastMoveCtx, ChessPiece::SpecificPositionsQuery::MOVE);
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


#define FIND_ITERATOR(attackedCellsPositions, pieceDestination, stopWhenAttackWillBeFound)\
	auto foundIt = std::ranges::find((attackedCellsPositions), (pieceDestination), &IsCellAttacked::cellPosition);\
	if (foundIt != (attackedCellsPositions).end())\
	{\
		foundIt->isAttacked = true;\
		if ((stopWhenAttackWillBeFound))\
			return;\
	}

void BaseChessboard::SetWhichCellsIsAttacked(
	std::span<IsCellAttacked> cellsPositions, 
	bool byWhite, 
	const Move::MoveContext* trialMoveCtx,
	bool stopWhenAttackWillBeFound
) const
{
	const Move::MoveContext& lastMoveCtx = trialMoveCtx == nullptr ? _lastMoveCtx : *trialMoveCtx;
	Vector2 piecePosition{};
    for (std::size_t y = 0; y < CHESSBOARD_SIZE; ++y)
    {
		for (std::size_t x = 0; x < CHESSBOARD_SIZE; ++x)
		{
			piecePosition = {static_cast<int>(x), static_cast<int>(y)};
			std::shared_ptr<const ChessPiece> piece = Move::GetPieceInNextMove(lastMoveCtx, piecePosition);
			if (piece == nullptr || piece->GetIsWhite() != byWhite)
				continue;

			bool hadFirstMove = piece->GetHadFirstMove();

			std::size_t fullPathsCount = piece->GetCountOfFullPaths();
			for (std::size_t i = 0; i < fullPathsCount; ++i)
			{
				for (const auto& pathForMove : piece->GetFullPathForMove(i))
				{
					Vector2 destination = piecePosition + pathForMove.GetPosition();
					INITIAL_CON_FOR_POS(destination, pathForMove, hadFirstMove);

					if (pathForMove.HasModifiers(Move::Modifiers::MOVE_WITH_CAPTURING))
					{
						FIND_ITERATOR(cellsPositions, destination, stopWhenAttackWillBeFound);
					}

					if (Move::GetPieceInNextMove(lastMoveCtx, destination) != nullptr)
					{
						if(!pathForMove.HasModifiers(Move::Modifiers::CONTINUE_DESPITE_PIECES))
							break;
					}
					else if (!pathForMove.HasModifiers(Move::Modifiers::MOVE_TO_EMPTY_CELL))
					{
						if(!pathForMove.HasModifiers(Move::Modifiers::CONTINUE_DESPITE_FLAGS))
							break;
					}
				}
			}

			auto specificPositions = piece->GetSpecificAbsolutePositions(lastMoveCtx, ChessPiece::SpecificPositionsQuery::ATTACK);
			for (const auto& specificPos : specificPositions)
				if (specificPos.capturablePiecePosition.has_value())
				{
					FIND_ITERATOR(cellsPositions, *specificPos.capturablePiecePosition, stopWhenAttackWillBeFound);
				}
		}
    }
}
#undef FIND_ITERATOR

bool BaseChessboard::IsItAnymate(std::vector<std::size_t>& kingIndices) const
{
	std::erase_if(kingIndices, [allKingsCount = _lastCheckedKingsTeam.size()](std::size_t el){
		return el >= allKingsCount;
	});

	if (kingIndices.empty())
		return false;

	bool didWhiteGetCheckmated = _lastCheckedKingsTeam[0]->GetIsWhite();
	auto onePiecesTeamView = _cells | std::views::transform([](const BaseBoardCell& el){
		return el.GetChessPiece();
	}) | std::views::filter([didWhiteGetCheckmated](const auto& piece){
		return piece != nullptr && piece->GetIsWhite() == didWhiteGetCheckmated;
	});

	for (const auto& piece : onePiecesTeamView)
	{
		bool isPieceWhite = piece->GetIsWhite();
		bool hadPieceFirstMove = piece->GetHadFirstMove();
		std::size_t pathsForMoveCount = piece->GetCountOfFullPaths();
		for (std::size_t i = 0; i < pathsForMoveCount; ++i)
		{
			for (const auto& pathForMove : piece->GetFullPathForMove(i))
			{
				Vector2 destination = piece->GetPosition() + pathForMove.GetPosition();

				INITIAL_CON_FOR_POS(destination, pathForMove, hadPieceFirstMove);
				std::shared_ptr<ChessPiece> potentOppositePiece = _cells[CalculateCellIndex(destination)].GetChessPiece();
				if (potentOppositePiece != nullptr)
				{
					if (potentOppositePiece->GetIsWhite() == isPieceWhite || !pathForMove.HasModifiers(Move::Modifiers::MOVE_WITH_CAPTURING))\
					{
						CONTINUE_OR_BREAK_IF(pathForMove, Move::Modifiers::CONTINUE_DESPITE_PIECES);\
					}
				}
				else if (!pathForMove.HasModifiers(Move::Modifiers::MOVE_TO_EMPTY_CELL))\
				{
					CONTINUE_OR_BREAK_IF(pathForMove, Move::Modifiers::CONTINUE_DESPITE_FLAGS);
				}

				std::vector<std::size_t> kingIndicesCopy = kingIndices;
				AreKingsInDanger(
					kingIndicesCopy, 
					piece, 
					{destination, destination}, 
					false
				);
				if (kingIndicesCopy.empty())
					return false;
			}
		}

		auto specificPositions = piece->GetSpecificAbsolutePositions(_lastMoveCtx, ChessPiece::SpecificPositionsQuery::MOVE);
		for (const auto& specificPos : specificPositions)
		{
			std::vector<std::size_t> kingIndicesCopy = kingIndices;
			AreKingsInDanger(kingIndicesCopy, piece, specificPos, false);
			if (kingIndicesCopy.empty())
				return false;
		}
	}

	return true;
}

#undef INITIAL_CON_FOR_POS
#undef CONTINUE_OR_BREAK_IF