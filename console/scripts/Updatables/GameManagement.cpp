#include "GameManagement.h"

GameManagement& GameManagement::GetGameManagement() noexcept
{
	static GameManagement gameManagement;
	return gameManagement;	
}

void GameManagement::StartGame()
{
	_chessboard = std::make_shared<BaseChessboard>(8);
	_activePlayer = std::make_unique<Player>(true, _chessboard);
	_inactivePlayer = std::make_unique<Player>(false, _chessboard);

	_activePlayer->ActivateSelection();
}

Vector2 GameManagement::GetSizeOfActiveBlocks() const noexcept
{
	Vector2 sizeOfActiveBlocks{0, 0};
	sizeOfActiveBlocks += _chessboard->GetSizeInChars();
	return sizeOfActiveBlocks;
}

std::vector<TextBlock> GameManagement::GetActiveBlocks() const
{
	std::vector<TextBlock> textBlocks;
	textBlocks.reserve(1);
	textBlocks.emplace_back(_chessboard->BuildTextBlock({}, {}));
	return textBlocks;
}

void GameManagement::Update()
{
	while (_currentGameState != GameState::OFF)
	{
		Blinkable::UpdateAll();

		Console::ResetCaret();
		if(Console::DoesThisFitInConsole(GetSizeOfActiveBlocks()))
			Console::DrawTextBlocks(GetActiveBlocks());
		else
			Console::DrawWstring(L"Not enough space for GUI");

		Console::RefreshConsoleAfterCaret();

		ProcessKeyboardInput(Console::GetKeyboardInput());
	}
}

void GameManagement::FinishMove()
{
	if (_activePlayer->FinishMove(_inactivePlayer.get()))
	{
		_inactivePlayer->EraseNecessaryPieces();
		_activePlayer->DeactivateSelection();
		
		if (_inactivePlayer->GetIsAtLeastOneKingGotStucked())
			_currentGameState = GameState::GAME_OVER;
		else
		{
			_activePlayer.swap(_inactivePlayer);
			_activePlayer->ActivateSelection();
			_chessboard->SetIsInverted(!_activePlayer->IS_ON_WHITE_TEAM);
			_currentGameState = GameState::PIECE_SELECTION;
		}
	}
}

void GameManagement::ProcessKeyboardInput(std::span<const KEY_EVENT_RECORD> keyboardEvents)
{

	for (const auto& event : keyboardEvents)
	{
		if (!event.bKeyDown)
			continue;
		for (DWORD i = 0; i < event.wRepeatCount; ++i)
		{
			if (event.dwControlKeyState == LEFT_CTRL_PRESSED)
			{
				if (event.wVirtualKeyCode == VK_F5)
					Console::RefreshConsole();
			}
			else
			{
				if (event.wVirtualKeyCode == VK_RETURN)
				{

					if (_currentGameState == GameState::PIECE_SELECTION)
					{
						if (_activePlayer->StartMove())
							_currentGameState = GameState::PATH_SELECTION;
					}
					else if (_currentGameState == GameState::PATH_SELECTION)
						FinishMove();
				}
				else if (event.wVirtualKeyCode == VK_ESCAPE)
				{
					if (_currentGameState == GameState::PATH_SELECTION)
					{
						_currentGameState = GameState::PIECE_SELECTION;
						_activePlayer->CancelMove();
					}
					else
						_currentGameState = GameState::OFF;
				}
				else if (VK_LEFT <= event.wVirtualKeyCode && event.wVirtualKeyCode <= VK_DOWN)
				{
					const Utilits::DeltaMove direction = static_cast<Utilits::DeltaMove>(event.wVirtualKeyCode);
					if (_currentGameState == GameState::PIECE_SELECTION)
						_activePlayer->GoToNextSelection(direction);
					else if (_currentGameState == GameState::PATH_SELECTION)
						_chessboard->SetNextMarkedCell(direction);
				}
			}
		}
	}
}