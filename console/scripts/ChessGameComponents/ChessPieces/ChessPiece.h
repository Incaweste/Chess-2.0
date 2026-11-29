#pragma once

#include <concepts>
#include <functional>
#include <memory>
#include <optional>
#include <ranges>
#include <vector>

#include "Blinkable.h"
#include "Console.h"
#include "Move.h"
#include "TextBlock.h"
#include "Vector2.h"

class ChessPiece : public Blinkable
{
public:
    class Key;

private:
    using RGB = TextBlock::RGB;
    using Color = TextBlock::Color;
    using Line = TextBlock::Line;

protected:
    wchar_t _character{};
    bool _isWhite = true;
    const RGB* _pieceColor{};
    Vector2 _position{-1, -1};
    std::vector<std::vector<Move::RelativePosition>> _pathsForMoves;
    bool _hadFirstMove = false;
    bool _isCapturable = false;
    bool _shouldBeErased = false;

private:
    const RGB* _defaultPieceColor;
    bool _isAlive = true;

public:
    constexpr ChessPiece(const Key& constructorKey, wchar_t type, bool isWhite, std::size_t pathsForMovesCount);

    virtual ~ChessPiece() = default;
    
    template <std::derived_from<ChessPiece> Piece>
    static std::unique_ptr<Piece> InitializeUniqueChessPiece(bool isWhite);
    template <std::derived_from<ChessPiece> Piece>
    static std::shared_ptr<Piece> InitializeSharedChessPiece(bool isWhite);

    constexpr bool GetIsWhite() const noexcept;
    constexpr const RGB* GetColor() const noexcept;
    constexpr Vector2 GetPosition() const noexcept;
    constexpr bool GetHadFirstMove() const noexcept;
    constexpr bool GetShouldItBeErased() const noexcept;
    constexpr std::size_t GetCountOfFullPaths() const noexcept;
    constexpr std::span<const Move::RelativePosition> GetFullPathForMove(int pathForMoveIndex) const;
    constexpr void SetPosition(Vector2 position, bool isPlayerMove) noexcept;
    constexpr void SetErasureMark() noexcept;

    virtual std::vector<Move::AbsolutePosition> GetSpecificAbsolutePositions(Move::LastMoveContext ctx) const noexcept 
    {
        return {};
    }

    void SetIsCapturable(bool isCapturable);
    void AddPiece(Line& line) const;

    void Update() override;
protected:
    virtual void InitializePathsForMoves() = 0;
};

#include "ChessPiece.inl"