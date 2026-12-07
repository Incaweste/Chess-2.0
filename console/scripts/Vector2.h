#pragma once

class Vector2
{
public:
    int row = 0;
    int col = 0;

    static const Vector2 ZERO;
    static const Vector2 ONE;
public:
    Vector2() noexcept = default;
    constexpr Vector2(int row, int col) noexcept : row{row}, col{col} 
    {
    }

    constexpr Vector2 operator-() const noexcept
    {
        return Vector2{-row, -col};
    }

    constexpr Vector2& operator+=(const Vector2& other) noexcept
    {
        row += other.row;
        col += other.col;
        return *this;
    }

    constexpr Vector2& operator-=(const Vector2& other) noexcept
    {
        row -= other.row;
        col -= other.col;
        return *this;
    }

    constexpr Vector2& operator*=(int other) noexcept
    {
        row *= other;
        col *= other;
        return *this;
    }

    constexpr Vector2& operator/=(int other)
    {
        row /= other;
        col /= other;
        return *this;
    }

    constexpr bool operator==(const Vector2&) const noexcept = default;

    constexpr int GetVectorLengthSquared() const noexcept
    {
        return row * row + col * col;
    }

    friend constexpr Vector2 operator+(Vector2 first, const Vector2& second) noexcept
    {
        return first += second;
    }

    friend constexpr Vector2 operator-(Vector2 first, const Vector2& second) noexcept
    {
        return Vector2{first.row - second.row, first.col - second.col};
    }

    friend constexpr Vector2 operator*(Vector2 vector, int factor)
    {
        return vector *= factor;        
    }

    friend constexpr Vector2 operator/(Vector2 vector, int factor)
    {
        return vector /= factor;        
    }

    friend constexpr Vector2 operator*(int factor, Vector2 vector) noexcept
    {
        return vector * factor;
    }

    friend constexpr Vector2 operator/(int factor, Vector2 vector)
    {
        return vector / factor;
    }

    constexpr Vector2 Normalize() const noexcept
    {
        return {(row > 0) - (row < 0), (col > 0) - (col < 0)};
    }
};

inline constexpr Vector2 Vector2::ZERO{0, 0};
inline constexpr Vector2 Vector2::ONE{1, 1};