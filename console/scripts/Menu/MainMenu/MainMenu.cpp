#include <windows.h>
#undef RGB

#include "MainMenu.h"

MainMenu::MainMenu() : InfoWindowBase()
{
    _items = {
        { L"Start game", GameState::PIECE_SELECTION },
        { L"Restart game", GameState::RESTART_GAME },
        //{ L"Inventory", MenuAction::Inventory },
        //{ L"Shop", MenuAction::Shop },
        //{ L"Controls", MenuAction::Controls },
        { L"Exit", GameState::OFF },
    };

    _title = L"Chess 2.0";

    _totalWidth = GetMaxWidth() + _LEFT_RIGHT_INDENTS;
    _totalHeight = _items.size() + _UP_BOTTOM_INDENTS;

    _boundaryIndices = {1};
}

int MainMenu::GetMaxWidth() const
{
    size_t maxLength = 0;

    for (const auto& item : _items)
    {
        if (item.text.length() > maxLength)
            maxLength = item.text.length();
    }

    maxLength = (_title.length() > maxLength) ? _title.length() : maxLength;

    return maxLength;
}

TextBlock MainMenu::BuildContent(const RGB* outsideTextColor, const RGB* outsideBGColor) const
{
    TextBlock content(_totalHeight, _totalWidth, outsideTextColor, outsideBGColor, true);

    content[_TITLE_ROW].AddChars((_totalWidth - _title.length()) / 2);
    content[_TITLE_ROW] += _title;

    for (std::size_t i = 0; i < _items.size(); ++i)
    {
        Line& line = content[_FIRST_ITEM_ROW + i];
        line += L' ';
        line += (i == _selectedIndex ? L'>' : L' ');
        line += _items[i].text;
    }

    return content;
}

std::optional<GameState> MainMenu::HandleMenuSelect(int virtualKeyCode)
{
    if (virtualKeyCode == VK_UP)
    {
        if (_selectedIndex > 0)
            --_selectedIndex;
    }
    else if (virtualKeyCode == VK_DOWN)
    {
        if (_selectedIndex < (_items.size()-1))
            ++_selectedIndex;
    }
    else if (virtualKeyCode == VK_RETURN)
    {
        return SelectItem();
    }
    return std::nullopt;
}

std::optional<GameState> MainMenu::SelectItem() const
{
    if (_selectedIndex < _items.size())
        return _items[_selectedIndex].nextState;

    return std::nullopt;
}