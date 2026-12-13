#include "Console.h"

Console::~Console()
{
    ShowCursor();
    Restore();
}

bool Console::Enable()
{
    static Console console{};

    bool ansiEnabled = false;

    if (IsValid(OUTPUT_HANDLE) && GetConsoleMode(OUTPUT_HANDLE, &_oldOutMode))
    {
        _outSaved = true;
        const DWORD wanted = _oldOutMode | ENABLE_PROCESSED_OUTPUT | ENABLE_VIRTUAL_TERMINAL_PROCESSING;
        ansiEnabled = (wanted == _oldOutMode) || SetConsoleMode(OUTPUT_HANDLE, wanted);
    }

    if (IsValid(INPUT_HANDLE) && GetConsoleMode(INPUT_HANDLE, &_oldInMode))
    {
        _inSaved = true;
        SetConsoleMode(INPUT_HANDLE, (_oldInMode | ENABLE_EXTENDED_FLAGS) & ~ENABLE_QUICK_EDIT_MODE);
    }

    return ansiEnabled;
}

void Console::Restore()
{
    if (_outSaved) { SetConsoleMode(OUTPUT_HANDLE, _oldOutMode); _outSaved = false; }
    if (_inSaved)  { SetConsoleMode(INPUT_HANDLE, _oldInMode);   _inSaved = false; }
}

std::vector<KEY_EVENT_RECORD> Console::GetKeyboardInput()
{
    DWORD pendingInputEventsCount = 0;

    if (!GetNumberOfConsoleInputEvents(INPUT_HANDLE, &pendingInputEventsCount))
        throw std::system_error(static_cast<int>(GetLastError()), std::system_category(), "GetNumberOfConsoleInputEvents");

    if (pendingInputEventsCount == 0)
        return {};

    DWORD readInputEventsCount = 0;
    INPUT_RECORD inputs[MAX_EVENTS_PER_CALL]{};
    if(!ReadConsoleInputW(INPUT_HANDLE, inputs, MAX_EVENTS_PER_CALL, &readInputEventsCount))
        throw std::system_error(static_cast<int>(GetLastError()), std::system_category(), "ReadConsoleInputW");

    std::vector<KEY_EVENT_RECORD> keyboardEvents;
    keyboardEvents.reserve(readInputEventsCount);

    for (DWORD i = 0; i < readInputEventsCount; ++i)
    {
        if (inputs[i].EventType == KEY_EVENT)
            keyboardEvents.push_back(inputs[i].Event.KeyEvent);
    }

    return keyboardEvents;
}

bool Console::DoesThisFitInConsole(Vector2 size)
{
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (!GetConsoleScreenBufferInfo(OUTPUT_HANDLE, &info))
        return false;

    std::size_t consoleRowCnt = info.srWindow.Bottom - info.srWindow.Top + 1;
    std::size_t consoleColCnt = info.srWindow.Right - info.srWindow.Left + 1;

    return size.row <= consoleRowCnt && size.col <= consoleColCnt;
}

void Console::ResetCaret()
{
    DrawWstring(L"\033[1;1H");
}

void Console::RefreshConsoleAfterCaret()
{
    DrawWstring(L"\033[J");
}

void Console::RefreshConsole()
{
    DrawWstring(L"\033[2J\033[3J");
    ResetCaret();
}

void Console::ShowCursor()
{
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(OUTPUT_HANDLE, &cursorInfo);

    cursorInfo.bVisible = TRUE;

    SetConsoleCursorInfo(OUTPUT_HANDLE, &cursorInfo);
}

void Console::HideCursor()
{
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(OUTPUT_HANDLE, &cursorInfo);

    cursorInfo.bVisible = FALSE;

    SetConsoleCursorInfo(OUTPUT_HANDLE, &cursorInfo);
}

void Console::DrawTextBlocks(std::span<const TextBlock> squaredFilledTextBlocks)
{
    auto notEmptyTextBlocks = squaredFilledTextBlocks | std::views::filter([](const TextBlock& value){
        return value.GetLinesCount() > 0; 
    });
    std::wstring result;

    result += GetInOneLine(squaredFilledTextBlocks);
    DrawWstring(result);
}

void Console::DrawWstring(std::wstring_view wst)
{
    while (!wst.empty())
    {
        const DWORD charsCount = static_cast<DWORD>(std::min(wst.size(), MAX_WRITABLE_CHUNK_CHARS));
        DWORD writtenChars = 0;

        if (!WriteConsoleW(OUTPUT_HANDLE, wst.data(), charsCount, &writtenChars, nullptr))
            throw std::system_error(static_cast<int>(GetLastError()), std::system_category(), "WriteConsoleW");
        else if (writtenChars == 0)
            throw std::runtime_error("WriteConsoleW has written no characters");

        wst.remove_prefix(writtenChars);
    }
}