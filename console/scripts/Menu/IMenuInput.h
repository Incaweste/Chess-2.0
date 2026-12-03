#pragma once

#include <optional>

#include "GameState.h"

class IMenuInput
{
public:
    virtual ~IMenuInput() = default;
    virtual std::optional<GameState> HandleMenuSelect(int virtualKeyCode) = 0;
};