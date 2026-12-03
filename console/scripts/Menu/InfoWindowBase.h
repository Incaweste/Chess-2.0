#pragma once

#include <cstddef>
#include <vector>

#include "ITextBlockManager.h"
#include "TextBlock.h"
#include "Vector2.h"

class InfoWindowBase : public ITextBlockManager
{
protected:
    using RGB = TextBlock::RGB;
    using Line = TextBlock::Line;

protected:
    int _totalWidth = 0;
    int _totalHeight = 0;

    int _shiftAlongX = 1;
    int _shiftAlongY = 1;

    std::vector<int> _boundaryIndices;

public:
    InfoWindowBase() = default;
    ~InfoWindowBase() override;

    void SetShift(int shiftAlongX, int shiftAlongY);

    Vector2 GetSizeInChars() const noexcept override;

    TextBlock BuildTextBlock(const RGB* outsideTextColor, const RGB* outsideBGColor) const override;

protected:
    virtual TextBlock BuildContent(const RGB* outsideTextColor, const RGB* outsideBGColor) const = 0;

private:
    struct FrameParts final
    {
        static inline constexpr wchar_t HORIZONTAL_BORDER = L'\u2501';
        static inline constexpr wchar_t VERTICAL_BORDER = L'\u2503';
        static inline constexpr wchar_t BOUNDARY_LEFT = L'\u2523';
        static inline constexpr wchar_t BOUNDARY_RIGHT = L'\u252B';
        static inline constexpr wchar_t BOUNDARY_TOP = L'\u2533';
        static inline constexpr wchar_t BOUNDARY_BOTTOM = L'\u253B';
        static inline constexpr wchar_t TOP_LEFT_CORNER = L'\u250F';
        static inline constexpr wchar_t TOP_RIGHT_CORNER = L'\u2513';
        static inline constexpr wchar_t BOTTOM_LEFT_CORNER = L'\u2517';
        static inline constexpr wchar_t BOTTOM_RIGHT_CORNER = L'\u251B';

        FrameParts() = delete;
    };

    bool IsBoundary(std::size_t innerRowIndex) const;
};