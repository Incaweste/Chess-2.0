#pragma once

#include <concepts>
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
    enum SpecificPositionsQuery
    {
        MOVE,
        ATTACK
    };
protected:
    class Key;

protected:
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

private:
    const RGB* _defaultPieceColor;
    bool _shouldBeErased = false;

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
    constexpr std::span<const Move::RelativePosition> GetFullPathForMove(std::size_t pathForMoveIndex) const noexcept;
    constexpr void SetPosition(Vector2 position, bool isPlayerMove) noexcept;
    constexpr void SetErasureMark() noexcept;

    virtual std::vector<Move::AbsolutePosition> GetSpecificAbsolutePositions(const Move::MoveContext& ctx, SpecificPositionsQuery query) const 
    {
        return {};
    }

    void SetIsCapturable(bool isCapturable);

    virtual void CompleteSpecificMove(Move::AbsolutePosition move, const Move::MoveContext& ctx)
    {
    }

    void AddPiece(Line& line) const;

    void Update() override;
protected:
    constexpr const RGB* GetDefaultPieceColor() const noexcept;
    virtual void InitializePathsForMoves() = 0;
};

#include "ChessPiece.inl"