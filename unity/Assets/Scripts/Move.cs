using System;
using UnityEngine;

public static class Move
{
    [Flags]
    public enum Modifiers
    {
        None = 0,
        MoveToEmptyCell = 1,
        MoveWithCapturing = 2,
        ContinueDespiteBorders = 4,
        ContinueDespitePieces = 8,
        ContinueDespiteFlags = 16,
        CanBeFirstOnly = 32
    }

    public readonly struct RelativePosition
    {
        public readonly Vector2Int Offset;
        public readonly Modifiers Flags;

        public RelativePosition(Vector2Int offset, Modifiers flags)
        {
            Offset = offset;
            Flags = flags;
        }

        public bool HasModifiers(Modifiers modifiers)
        {
            return (Flags & modifiers) != 0;
        }
    }

    public readonly struct AbsolutePosition
    {
        public readonly Vector2Int Destination;
        public readonly Vector2Int? CapturablePiecePosition;

        public AbsolutePosition(Vector2Int destination)
        {
            Destination = destination;
            CapturablePiecePosition = null;
        }

        public AbsolutePosition(Vector2Int destination, Vector2Int capturablePiecePosition)
        {
            Destination = destination;
            CapturablePiecePosition = capturablePiecePosition;
        }
    }
}