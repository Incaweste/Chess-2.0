//DON'T EDIT
#include <stdexcept>

#include "GameManagement.h"
#include "Console.h"

int main()
{
    if (!Console::Enable())
    {
        throw std::runtime_error("Failed to enable console Unicode and ANSI support.");
    }
    Console::HideCursor();

    GameManagement& gameManagement = GameManagement::GetGameManagement();
    gameManagement.Update();

    return 0;
}