#pragma once
#include <compare>
#include <ostream>

class PieceValue
{
private:
    int _units;
public:
    explicit PieceValue(int units = 0);
    bool operator==(const PieceValue& other) const = default;
    auto operator<=>(const PieceValue& other) const = default;
    PieceValue& operator+=(const PieceValue& other);
    friend std::wostream& operator<<(std::wostream& stream, const PieceValue& value);
};

PieceValue operator+(PieceValue left, const PieceValue& right);
