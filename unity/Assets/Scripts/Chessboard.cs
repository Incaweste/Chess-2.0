using System;
using System.Collections.Generic;
using UnityEngine;

public class Chessboard : BaseBoard
{
    public readonly struct PiecePlacement
    {
        public readonly ChessPiece.PieceType Type;
        public readonly ChessPiece.PieceColor Color;
        public readonly Vector2Int Coordinates;

        public PiecePlacement(ChessPiece.PieceType type, ChessPiece.PieceColor color, Vector2Int coordinates)
        {
            Type = type;
            Color = color;
            Coordinates = coordinates;
        }
    }

    [Serializable]
    private struct PieceSprite
    {
        public ChessPiece.PieceType type;
        public ChessPiece.PieceColor color;
        public Sprite sprite;
    }

    [SerializeField] private PieceSprite[] pieceSprites;

    private static readonly ChessPiece.PieceType[] BackRank =
    {
        ChessPiece.PieceType.Rook, ChessPiece.PieceType.Knight, ChessPiece.PieceType.Bishop,
        ChessPiece.PieceType.Queen, ChessPiece.PieceType.King,
        ChessPiece.PieceType.Bishop, ChessPiece.PieceType.Knight, ChessPiece.PieceType.Rook
    };

    public override int Rows => 8;
    public override int Columns => 8;

    public override string GetNotation(Vector2Int coordinates)
    {
        return $"{(char)('a' + coordinates.y)}{Rows - coordinates.x}";
    }

    public Sprite GetPieceSprite(ChessPiece.PieceType type, ChessPiece.PieceColor color)
    {
        foreach (var entry in pieceSprites)
        {
            if (entry.type == type && entry.color == color)
                return entry.sprite;
        }

        return null;
    }

    public IEnumerable<PiecePlacement> GetStartingPieces()
    {
        for (int y = 0; y < Columns; ++y)
        {
            yield return new PiecePlacement(BackRank[y], ChessPiece.PieceColor.Black, new Vector2Int(0, y));
            yield return new PiecePlacement(ChessPiece.PieceType.Pawn, ChessPiece.PieceColor.Black, new Vector2Int(1, y));
            yield return new PiecePlacement(ChessPiece.PieceType.Pawn, ChessPiece.PieceColor.White, new Vector2Int(Rows - 2, y));
            yield return new PiecePlacement(BackRank[y], ChessPiece.PieceColor.White, new Vector2Int(Rows - 1, y));
        }
    }
}