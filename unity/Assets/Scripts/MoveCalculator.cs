using System;
using System.Collections.Generic;
using UnityEngine;

public class MoveCalculator
{
    private readonly BaseBoard board;

    public MoveCalculator(BaseBoard board)
    {
        this.board = board;
    }

    public List<Move.AbsolutePosition> CalculateAllowedMoves(ChessPiece piece)
    {
        var allowedMoves = new List<Move.AbsolutePosition>();

        if (piece == null || piece.CurrentCell == null)
            return allowedMoves;

        Vector2Int anchoredPosition = piece.CurrentCell.Coordinates;

        foreach (var path in piece.Paths)
        {
            foreach (var relative in path)
            {
                Vector2Int position = anchoredPosition + relative.Offset;

                if (!board.IsInside(position.x, position.y))
                {
                    if (relative.HasModifiers(Move.Modifiers.ContinueDespiteBorders))
                        continue;
                    break;
                }

                if (relative.HasModifiers(Move.Modifiers.CanBeFirstOnly) && piece.HadFirstMove)
                {
                    if (relative.HasModifiers(Move.Modifiers.ContinueDespiteFlags))
                        continue;
                    break;
                }

                ChessPiece other = board.GetCell(position.x, position.y).Piece;

                if (other != null)
                {
                    if (relative.HasModifiers(Move.Modifiers.MoveWithCapturing)
                        && other.Color != piece.Color
                        && !IsOwnKingAttacked(piece, position))
                    {
                        allowedMoves.Add(new Move.AbsolutePosition(position, position));
                    }

                    if (relative.HasModifiers(Move.Modifiers.ContinueDespitePieces))
                        continue;
                    break;
                }

                if (relative.HasModifiers(Move.Modifiers.MoveToEmptyCell))
                {
                    if (!IsOwnKingAttacked(piece, position))
                        allowedMoves.Add(new Move.AbsolutePosition(position));
                }
                else
                {
                    if (relative.HasModifiers(Move.Modifiers.ContinueDespiteFlags))
                        continue;
                    break;
                }
            }
        }

        // TODO: особые ходы (рокировка, взятие на проходе, превращение пешки)

        return allowedMoves;
    }

    public List<Vector2Int> GetAttackedKings(ChessPiece.PieceColor color)
    {
        var attackedKings = new List<Vector2Int>();

        foreach (var kingPosition in FindKings(color))
        {
            if (IsAttacked(color, new List<Vector2Int> { kingPosition }, PieceOnBoard))
                attackedKings.Add(kingPosition);
        }

        return attackedKings;
    }

    private bool IsOwnKingAttacked(ChessPiece movingPiece, Vector2Int destination)
    {
        Vector2Int from = movingPiece.CurrentCell.Coordinates;

        ChessPiece PieceAt(Vector2Int position)
        {
            if (position == from)
                return null;

            if (position == destination)
                return movingPiece;

            return PieceOnBoard(position);
        }

        List<Vector2Int> kingPositions = FindKings(movingPiece.Color);

        for (int i = 0; i < kingPositions.Count; ++i)
        {
            if (kingPositions[i] == from)
                kingPositions[i] = destination;
        }

        return IsAttacked(movingPiece.Color, kingPositions, PieceAt);
    }

    private ChessPiece PieceOnBoard(Vector2Int position)
    {
        return board.GetCell(position.x, position.y).Piece;
    }

    private List<Vector2Int> FindKings(ChessPiece.PieceColor color)
    {
        var kingPositions = new List<Vector2Int>();

        for (int x = 0; x < board.Rows; ++x)
        {
            for (int y = 0; y < board.Columns; ++y)
            {
                ChessPiece piece = board.GetCell(x, y).Piece;

                if (piece != null && piece.Type == ChessPiece.PieceType.King && piece.Color == color)
                    kingPositions.Add(new Vector2Int(x, y));
            }
        }

        return kingPositions;
    }

    private bool IsAttacked(
        ChessPiece.PieceColor defenderColor,
        List<Vector2Int> targets,
        Func<Vector2Int, ChessPiece> pieceAt)
    {
        if (targets.Count == 0)
            return false;

        for (int x = 0; x < board.Rows; x++)
        {
            for (int y = 0; y < board.Columns; y++)
            {
                var position = new Vector2Int(x, y);
                ChessPiece attacker = pieceAt(position);

                if (attacker == null || attacker.Color == defenderColor)
                    continue;

                if (AttacksAnyOf(attacker, position, targets, pieceAt))
                    return true;
            }
        }

        return false;
    }

    private bool AttacksAnyOf(
        ChessPiece attacker,
        Vector2Int piecePosition,
        List<Vector2Int> targets,
        Func<Vector2Int, ChessPiece> pieceAt)
    {
        foreach (var path in attacker.Paths)
        {
            foreach (var relative in path)
            {
                Vector2Int destination = piecePosition + relative.Offset;

                if (!board.IsInside(destination.x, destination.y))
                {
                    if (relative.HasModifiers(Move.Modifiers.ContinueDespiteBorders))
                        continue;
                    break;
                }

                if (relative.HasModifiers(Move.Modifiers.CanBeFirstOnly) && attacker.HadFirstMove)
                {
                    if (relative.HasModifiers(Move.Modifiers.ContinueDespiteFlags))
                        continue;
                    break;
                }

                if (relative.HasModifiers(Move.Modifiers.MoveWithCapturing) && targets.Contains(destination))
                    return true;

                if (pieceAt(destination) != null)
                {
                    if (!relative.HasModifiers(Move.Modifiers.ContinueDespitePieces))
                        break;
                }
                else if (!relative.HasModifiers(Move.Modifiers.MoveToEmptyCell))
                {
                    if (!relative.HasModifiers(Move.Modifiers.ContinueDespiteFlags))
                        break;
                }
            }
        }

        // TODO: особые атаки (взятие на проходе)

        return false;
    }
}