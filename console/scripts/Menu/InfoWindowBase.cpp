#include "InfoWindowBase.h"

#include <algorithm>

InfoWindowBase::~InfoWindowBase() = default;

void InfoWindowBase::SetShift(int shiftAlongX, int shiftAlongY)
{
    _shiftAlongX = shiftAlongX;
    _shiftAlongY = shiftAlongY;
}

Vector2 InfoWindowBase::GetSizeInChars() const noexcept
{
    return Vector2{_shiftAlongY - 1 + _totalHeight + 2, _shiftAlongX - 1 + _totalWidth + 2};
}

bool InfoWindowBase::IsBoundary(std::size_t innerRowIndex) const
{
    return std::find(
        _boundaryIndices.begin(),
        _boundaryIndices.end(),
        static_cast<int>(innerRowIndex)
    ) != _boundaryIndices.end();
}

TextBlock InfoWindowBase::BuildTextBlock(const RGB* outsideTextColor, const RGB* outsideBGColor) const
{
    const std::size_t innerWidth = static_cast<std::size_t>(_totalWidth);
    const std::size_t innerHeight = static_cast<std::size_t>(_totalHeight);
    const std::size_t frameWidth = innerWidth + 2;
    const std::size_t topPadding = static_cast<std::size_t>(_shiftAlongY - 1);
    const std::size_t leftGap = static_cast<std::size_t>(_shiftAlongX - 1);

    const TextBlock content = BuildContent(outsideTextColor, outsideBGColor);

    TextBlock window(topPadding + innerHeight + 2, frameWidth, outsideTextColor, outsideBGColor, true, leftGap);

    auto addHorizontalLine = [innerWidth](Line& line, wchar_t left, wchar_t right)
    {
        line += left;
        line.AddChars(innerWidth, FrameParts::HORIZONTAL_BORDER);
        line += right;
    };

    for (std::size_t i = 0; i < topPadding; ++i)
        window[i].AddChars(frameWidth);

    addHorizontalLine(window[topPadding], FrameParts::TOP_LEFT_CORNER, FrameParts::TOP_RIGHT_CORNER);

    for (std::size_t i = 0; i < innerHeight; ++i)
    {
        Line& line = window[topPadding + 1 + i];

        if (IsBoundary(i))
        {
            addHorizontalLine(line, FrameParts::BOUNDARY_LEFT, FrameParts::BOUNDARY_RIGHT);
            continue;
        }

        line += FrameParts::VERTICAL_BORDER;
        if (i < content.GetLinesCount())
        {
            line += content[i];

            const std::size_t contentWidth = content[i].GetWidth();
            if (contentWidth < innerWidth)
                line.AddChars(innerWidth - contentWidth);
        }
        else
            line.AddChars(innerWidth);
        line += FrameParts::VERTICAL_BORDER;
    }

    addHorizontalLine(
        window[topPadding + innerHeight + 1],
        FrameParts::BOTTOM_LEFT_CORNER,
        FrameParts::BOTTOM_RIGHT_CORNER
    );

    return window;
}