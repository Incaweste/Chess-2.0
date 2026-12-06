#pragma once

#include <optional>
#include <string>
#include <vector>

#include "GameState.h"
#include "IMenuInput.h"
#include "InfoWindowBase.h"

class MainMenu : public InfoWindowBase, public IMenuInput
{
private:
    struct MenuItem final
    {
        std::wstring text;
        GameState nextState;
    };

    std::wstring _title;
    std::vector<MenuItem> _items;

    std::size_t _selectedIndex = 0;

    constexpr inline static int _LEFT_RIGHT_INDENTS = 4;
    constexpr inline static int _UP_BOTTOM_INDENTS = 2;

    constexpr inline static std::size_t _TITLE_ROW = 0;
    constexpr inline static std::size_t _FIRST_ITEM_ROW = 2;

public:
    MainMenu();

    int GetMaxWidth() const;

    std::optional<GameState> HandleMenuSelect(int virtualKeyCode) override;
    std::optional<GameState> SelectItem() const;

protected:
    TextBlock BuildContent(const RGB* outsideTextColor, const RGB* outsideBGColor) const override;
};