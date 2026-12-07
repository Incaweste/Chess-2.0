#include "PieceValue.h"
#include <limits>
#include <stdexcept>

PieceValue::PieceValue(int units) : _units{units}
{
    if (units < 0)
        throw std::invalid_argument("A piece value cannot be negative.");
}

PieceValue& PieceValue::operator+=(const PieceValue& other)
{
    if (other._units > std::numeric_limits<int>::max() - _units)
        throw std::overflow_error("The piece value is too large.");
    _units += other._units;
    return *this;
}

PieceValue operator+(PieceValue left, const PieceValue& right)
{
    left += right;
    return left;
}

std::wostream& operator<<(std::wostream& stream, const PieceValue& value)
{
    return stream << value._units;
}
