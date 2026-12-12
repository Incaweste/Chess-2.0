using System.Collections.Generic;
using UnityEngine;

public static class PiecePaths
{
    private const int MaxSlideDistance = 7;

    private const Move.Modifiers MoveOrCapture =
        Move.Modifiers.MoveToEmptyCell | Move.Modifiers.MoveWithCapturing;

    private static readonly Vector2Int[] Orthogonal =
    {
        new Vector2Int(-1, 0), new Vector2Int(1, 0), new Vector2Int(0, -1), new Vector2Int(0, 1)
    };

    private static readonly Vector2Int[] Diagonal =
    {
        new Vector2Int(-1, -1), new Vector2Int(-1, 1), new Vector2Int(1, -1), new Vector2Int(1, 1)
    };

    private static readonly Vector2Int[] KnightJumps =
    {
        new Vector2Int(-2, -1), new Vector2Int(-2, 1), new Vector2Int(-1, -2), new Vector2Int(-1, 2),
        new Vector2Int(1, -2), new Vector2Int(1, 2), new Vector2Int(2, -1), new Vector2Int(2, 1)
    };

    private static readonly Dictionary<(ChessPiece.PieceType, ChessPiece.PieceColor), Move.RelativePosition[][]> cache =
        new Dictionary<(ChessPiece.PieceType, ChessPiece.PieceColor), Move.RelativePosition[][]>();

    public static Move.RelativePosition[][] Get(ChessPiece.PieceType type, ChessPiece.PieceColor color)
    {
        var key = (type, color);

        if (!cache.TryGetValue(key, out var paths))
        {
            paths = Build(type, color);
            cache[key] = paths;
        }

        return paths;
    }

    private static Move.RelativePosition[][] Build(ChessPiece.PieceType type, ChessPiece.PieceColor color)
    {
        var paths = new List<Move.RelativePosition[]>();

        switch (type)
        {
            case ChessPiece.PieceType.Pawn:
                AddPawnPaths(paths, color);
                break;

            case ChessPiece.PieceType.Knight:
                AddSteps(paths, KnightJumps);
                break;

            case ChessPiece.PieceType.Bishop:
                AddSlides(paths, Diagonal);
                break;

            case ChessPiece.PieceType.Rook:
                AddSlides(paths, Orthogonal);
                break;

            case ChessPiece.PieceType.Queen:
                AddSlides(paths, Orthogonal);
                AddSlides(paths, Diagonal);
                break;

            case ChessPiece.PieceType.King:
                AddSteps(paths, Orthogonal);
                AddSteps(paths, Diagonal);
                break;
        }

        return paths.ToArray();
    }

    private static void AddPawnPaths(List<Move.RelativePosition[]> paths, ChessPiece.PieceColor color)
    {
        int forward = color == ChessPiece.PieceColor.White ? -1 : 1;

        paths.Add(new[]
        {
            new Move.RelativePosition(new Vector2Int(forward, 0), Move.Modifiers.MoveToEmptyCell),
            new Move.RelativePosition(new Vector2Int(2 * forward, 0),
                Move.Modifiers.MoveToEmptyCell | Move.Modifiers.CanBeFirstOnly)
        });

        paths.Add(new[] { new Move.RelativePosition(new Vector2Int(forward, -1), Move.Modifiers.MoveWithCapturing) });
        paths.Add(new[] { new Move.RelativePosition(new Vector2Int(forward, 1), Move.Modifiers.MoveWithCapturing) });
    }

    private static void AddSteps(List<Move.RelativePosition[]> paths, Vector2Int[] offsets)
    {
        foreach (var offset in offsets)
            paths.Add(new[] { new Move.RelativePosition(offset, MoveOrCapture) });
    }

    private static void AddSlides(List<Move.RelativePosition[]> paths, Vector2Int[] directions)
    {
        foreach (var direction in directions)
        {
            var path = new Move.RelativePosition[MaxSlideDistance];

            for (int distance = 1; distance <= MaxSlideDistance; ++distance)
                path[distance - 1] = new Move.RelativePosition(direction * distance, MoveOrCapture);

            paths.Add(path);
        }
    }
}