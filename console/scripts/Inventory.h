#pragma once
#include <algorithm>
#include <concepts>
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
            [&name](const auto& piece) { return piece->GetName() == name; });
        return found == _pieces.end() ? nullptr : *found;
    }

    std::shared_ptr<T> Find(const PieceValue& value) const
    {
        auto found = std::find_if(_pieces.begin(), _pieces.end(),
            [&value](const auto& piece) { return PieceValue(piece->GetChessPieceValue()) == value; });
        return found == _pieces.end() ? nullptr : *found;
    }

    const std::vector<std::shared_ptr<T>>& GetPieces() const
    {
        return _pieces;
    }

    PieceValue GetTotalValue() const
    {
        return std::accumulate(_pieces.begin(), _pieces.end(), PieceValue{},
            [](PieceValue total, const auto& piece) { return total + PieceValue(piece->GetChessPieceValue()); });
    }
};
