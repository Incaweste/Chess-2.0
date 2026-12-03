#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

class ConsoleSetup final
{
private:
    HANDLE _out = GetStdHandle(STD_OUTPUT_HANDLE);
    HANDLE _in = GetStdHandle(STD_INPUT_HANDLE);
    DWORD _oldOutMode = 0;
    DWORD _oldInMode = 0;
    bool _outSaved = false;
    bool _inSaved = false;

public:
    ConsoleSetup() = default;
    ConsoleSetup(const ConsoleSetup&) = delete;
    ConsoleSetup& operator=(const ConsoleSetup&) = delete;
    ~ConsoleSetup() { Restore(); }

    bool Enable() noexcept
    {
        bool ansiEnabled = false;

        if (IsValid(_out) && GetConsoleMode(_out, &_oldOutMode))
        {
            _outSaved = true;
            const DWORD wanted = _oldOutMode | ENABLE_PROCESSED_OUTPUT | ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            ansiEnabled = (wanted == _oldOutMode) || SetConsoleMode(_out, wanted);
        }

        if (IsValid(_in) && GetConsoleMode(_in, &_oldInMode))
        {
            _inSaved = true;
            SetConsoleMode(_in, (_oldInMode | ENABLE_EXTENDED_FLAGS) & ~ENABLE_QUICK_EDIT_MODE);
        }

        return ansiEnabled;
    }

    void Restore() noexcept
    {
        if (_outSaved) { SetConsoleMode(_out, _oldOutMode); _outSaved = false; }
        if (_inSaved)  { SetConsoleMode(_in, _oldInMode);   _inSaved = false; }
    }

private:
    static bool IsValid(HANDLE h) noexcept { return h != INVALID_HANDLE_VALUE && h != nullptr; }
};