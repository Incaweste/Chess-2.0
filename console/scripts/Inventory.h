#pragma once
#include <algorithm>
#include <concepts>
#include <functional>
#include <ranges>
#include <utility>
#include <memory>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>
#include "BaseChessPiece.h"
#include "PieceValue.h"

template<typename T>
requires std::derived_from<T, BaseChessPiece>
class Inventory
{
private:
    std::vector<std::shared_ptr<T>> _pieces;
    std::function<bool(const T&)> _filter = [](const T&) { return true; };
public:
    void Add(const std::shared_ptr<T>& piece)
    {
        if (!piece)
            throw std::invalid_argument("An inventory piece is required.");
        _pieces.push_back(piece);
    }

    template<typename U>
    requires std::derived_from<U, T> && std::copy_constructible<U>
    void AddCopy(const U& piece)
    {
        Add(std::make_shared<U>(piece));
    }

    std::shared_ptr<T> Find(const std::string& name) const
    {
        auto found = std::find_if(_pieces.begin(), _pieces.end(),
            [this, &name](const auto& piece) { return piece->GetName() == name && _filter(*piece); });
        return found == _pieces.end() ? nullptr : *found;
    }

    std::shared_ptr<T> Find(const PieceValue& value) const
    {
        auto found = std::find_if(_pieces.begin(), _pieces.end(),
            [this, &value](const auto& piece) { return PieceValue(piece->GetChessPieceValue()) == value && _filter(*piece); });
        return found == _pieces.end() ? nullptr : *found;
    }

    const std::vector<std::shared_ptr<T>>& GetPieces() const
    {
        return _pieces;
    }

    void SetFilter(std::function<bool(const T&)> filter)
    {
        if (!filter)
            throw std::invalid_argument("An inventory filter is required.");
        _filter = std::move(filter);
    }

    auto GetMatching() const
    {
        return _pieces | std::views::filter([this](const auto& piece) { return _filter(*piece); });
    }

    PieceValue GetTotalValue() const
    {
        return std::accumulate(_pieces.begin(), _pieces.end(), PieceValue{},
            [](PieceValue total, const auto& piece) { return total + PieceValue(piece->GetChessPieceValue()); });
    }
};
