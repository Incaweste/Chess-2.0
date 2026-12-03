//DON'T EDIT
#include <stdexcept>

#include "GameManagement.h"
#include "ConsoleSetup.h"
#include "Cursor.h"

int main()
{
    ConsoleSetup consoleSetup;
    if (!consoleSetup.Enable())
    {
        throw std::runtime_error("Failed to enable console Unicode and ANSI support.");
    }
    HideCursor();

    GameManagement& gameManagement = GameManagement::GetGameManagement();
    gameManagement.Update();

    ShowCursor();
    return 0;
}