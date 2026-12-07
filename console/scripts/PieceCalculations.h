#pragma once
#include <concepts>
#include <numeric>
#include <span>

template<typename T>
concept PieceNumber = (std::integral<T> || std::floating_point<T>) && !std::same_as<T, bool>;

template<PieceNumber T>
T SumValues(std::span<const T> values)
{
    return std::accumulate(values.begin(), values.end(), T{});
}
