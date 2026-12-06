#pragma once

#include <algorithm>
#include <iostream>
#include <ranges>
#include <span>
#include <stdexcept>
#include <system_error>
#include <windows.h>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#undef RGB

#include "Vector2.h"
#include "TextBlock.h"

class Console
{
private:
    static constexpr DWORD MAX_EVENTS_PER_CALL = 32;
    static constexpr std::size_t MAX_WRITABLE_CHUNK_CHARS = 32 * 1024;
    static inline const HANDLE INPUT_HANDLE = GetStdHandle(STD_INPUT_HANDLE);
    static inline const HANDLE OUTPUT_HANDLE = GetStdHandle(STD_OUTPUT_HANDLE);

    static inline DWORD _oldOutMode = 0;
    static  inline DWORD _oldInMode = 0;
    static  inline bool _outSaved = false;
    static  inline bool _inSaved = false;
public:
    ~Console();

    [[nodiscard]]
    static bool Enable();
    static void Restore();

    static std::vector<KEY_EVENT_RECORD> GetKeyboardInput();

    static bool DoesThisFitInConsole(Vector2 size);

    static void ResetCaret();
    static void RefreshConsoleAfterCaret();
    static void RefreshConsole();

    static void ShowCursor();
    static void HideCursor();

    static void DrawTextBlocks(std::span<const TextBlock> squaredFilledTextBlocks);
    static void DrawWstring(std::wstring_view wst);
private:
    explicit Console() = default;
    explicit constexpr Console(const Console&) = delete;
    constexpr Console& operator=(const Console&) = delete;

    static std::wstring GetInOneLine(std::ranges::forward_range auto&& notEmptyTextBlocks);
    constexpr static bool IsValid(HANDLE h) noexcept;
};

#include "Console.inl"