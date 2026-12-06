std::wstring Console::GetInOneLine(std::ranges::forward_range auto&& notEmptyTextBlocks)
{
    static TextBlock::Line resetLine = [](){
        TextBlock::Line rl;
        rl.ResetActiveColor(TextBlock::Line::ColorTarget::TEXT);
        rl.ResetActiveColor(TextBlock::Line::ColorTarget::BACKGROUND);
        return rl;
    }();
    static std::wstring_view resetColors = resetLine;

    std::size_t height = 0;
    std::size_t commonWidth = 0;
    std::size_t textBlocksCount = 0;

    for (const TextBlock& textBlock : notEmptyTextBlocks)
    {
        height = std::max(height, textBlock.GetLinesCount());
        commonWidth += textBlock.gapBefore + textBlock[0].GetWidth();
        ++textBlocksCount;
    }
    std::wstring result;
    result.reserve(height * commonWidth + height - 1 + (textBlocksCount * height + 1) * resetColors.size()); //must be dynamic
    result.append(resetColors);

    auto firstIt = notEmptyTextBlocks.begin();
    for (std::size_t y = 0; y < height; ++y)
    {
        if (y > 0)
            result += L'\n';
        for (std::size_t i = 0; i < textBlocksCount; ++i)
        {
            const TextBlock& textBlock = *(firstIt + i);    
            std::size_t linesCount = textBlock.GetLinesCount();
            if (linesCount == 0)
                continue;

            result.append(textBlock.gapBefore, L' ');

            if (y < linesCount)
            {
                result += static_cast<std::wstring_view>(textBlock[y]);
                result.append(resetColors);
            }
            else
                result.append(textBlock[0].GetWidth(), L' ');
        }
    }

    return result;
}

constexpr bool Console::IsValid(HANDLE h) noexcept 
{ 
    return h != INVALID_HANDLE_VALUE && h != nullptr; 
}