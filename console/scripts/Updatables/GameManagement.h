#pragma once

#include <windows.h>
#undef RGB

#include "AllMenuWindows.h"
#include "BaseChessboard.h"
#include "Blinkable.h"
#include "Console.h"
#include "GameState.h"
#include "IUpdatable.h"
#include "ITextBlockManager.h"
#include "Player.h"
#include "TextBlock.h"

class GameManagement : public IUpdatable
{
private:
    GameState _currentGameState = GameState::MAIN_MENU;

    std::shared_ptr<MainMenu> _mainMenu = std::make_shared<MainMenu>();
    std::shared_ptr<BaseChessboard> _chessboard;
    std::vector<std::shared_ptr<ITextBlockManager>> _activeBlocks{_mainMenu};

    std::shared_ptr<BaseChessboard> _chessboard;    
    std::unique_ptr<Player> _activePlayer;
    std::unique_ptr<Player> _inactivePlayer;
public:
    static GameManagement& GetGameManagement() noexcept;

    GameManagement(const GameManagement& other) = delete;
    GameManagement(GameManagement&& other) = delete;
    GameManagement& operator=(const GameManagement& other) = delete;
    GameManagement& operator=(GameManagement&& other) = delete;

    void StartGame();

    Vector2 GetSizeOfActiveBlocks() const noexcept;
    std::vector<TextBlock> GetActiveBlocks() const;
	void Update() override;

private:
    GameManagement() noexcept = default;
    ~GameManagement() noexcept = default;
    
    void SetActiveScreen(GameState newState);


    void FinishMove();
    void ProcessKeyboardInput(std::span<const KEY_EVENT_RECORD> keyboardEvents);
};