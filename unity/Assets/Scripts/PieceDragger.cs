using System.Collections.Generic;
using UnityEngine;
using UnityEngine.InputSystem;

public class PieceDragger : MonoBehaviour
{
    private BaseBoard board;
    private MoveCalculator moveCalculator;
    private TurnManager turnManager;
    private Camera mainCamera;

    private ChessPiece draggedPiece;
    private List<Move.AbsolutePosition> allowedMoves = new List<Move.AbsolutePosition>();

    private void Awake()
    {
        board = GetComponent<BaseBoard>();
        moveCalculator = new MoveCalculator(board);
        turnManager = GetComponent<TurnManager>();

        if (turnManager == null)
            turnManager = gameObject.AddComponent<TurnManager>();

        mainCamera = Camera.main;
    }

    private void Update()
    {
        Mouse mouse = Mouse.current;

        if (mouse == null)
            return;

        if (draggedPiece == null)
        {
            if (mouse.leftButton.wasPressedThisFrame)
                TryPickUp();

            return;
        }

        if (mouse.leftButton.wasReleasedThisFrame)
            Drop();
        else
            Drag();
    }

    private void TryPickUp()
    {
        Vector3 mouseWorld = GetMouseWorldPosition();
        Collider2D hit = Physics2D.OverlapPoint(mouseWorld);

        if (hit == null || !hit.TryGetComponent(out ChessPiece piece))
            return;

        if (!turnManager.CanMove(piece))
            return;

        draggedPiece = piece;
        allowedMoves = moveCalculator.CalculateAllowedMoves(piece);
        MarkAllowedCells(true);
        piece.SetDragging(true);
        Drag();
    }

    private void Drag()
    {
        Vector3 position = GetMouseWorldPosition();
        position.z = draggedPiece.transform.position.z;
        draggedPiece.transform.position = position;
    }

    private void Drop()
    {
        MarkAllowedCells(false);

        Cell target = board.GetCellAt(GetMouseWorldPosition());

        if (target != null && target != draggedPiece.CurrentCell && IsAllowed(target))
        {
            if (!target.IsEmpty)
                Capture(target.Piece);

            draggedPiece.PlaceOn(target, true);
            turnManager.EndTurn();
        }
        else
        {
            draggedPiece.ReturnToCell();
        }

        draggedPiece.SetDragging(false);
        draggedPiece = null;
        allowedMoves.Clear();
    }

    private void MarkAllowedCells(bool isMarked)
    {
        foreach (var move in allowedMoves)
        {
            Cell cell = board.GetCell(move.Destination.x, move.Destination.y);
            cell.SetMark(isMarked, isMarked && !cell.IsEmpty);
        }
    }

    private bool IsAllowed(Cell cell)
    {
        foreach (var move in allowedMoves)
        {
            if (move.Destination == cell.Coordinates)
                return true;
        }

        return false;
    }

    private void Capture(ChessPiece capturedPiece)
    {
        capturedPiece.CurrentCell.Piece = null;
        Destroy(capturedPiece.gameObject);
    }

    private Vector3 GetMouseWorldPosition()
    {
        Vector3 world = mainCamera.ScreenToWorldPoint(Mouse.current.position.ReadValue());
        world.z = board.transform.position.z;
        return world;
    }
}