using System.Collections.Generic;
using TMPro;
using UnityEngine;

public class TurnManager : MonoBehaviour
{
    public enum GameState { Playing, Checkmate, Stalemate }

    [SerializeField] private TMP_Text statusText;

    private BaseBoard board;
    private MoveCalculator moveCalculator;
    private readonly List<Cell> checkedKingCells = new List<Cell>();

    public ChessPiece.PieceColor CurrentColor { get; private set; } = ChessPiece.PieceColor.White;

    public GameState State { get; private set; } = GameState.Playing;

    private void Awake()
    {
        board = GetComponent<BaseBoard>();
        moveCalculator = new MoveCalculator(board);
    }

    private void Start()
    {
        UpdateStatusText();
    }

    public bool CanMove(ChessPiece piece)
    {
        return State == GameState.Playing && piece.Color == CurrentColor;
    }

    public void EndTurn()
    {
        ClearCheck();

        CurrentColor = CurrentColor == ChessPiece.PieceColor.White
            ? ChessPiece.PieceColor.Black
            : ChessPiece.PieceColor.White;

        MarkCheck();
        UpdateGameState();
        UpdateStatusText();
    }

    private void MarkCheck()
    {
        foreach (var kingPosition in moveCalculator.GetAttackedKings(CurrentColor))
        {
            Cell cell = board.GetCell(kingPosition.x, kingPosition.y);
            cell.SetCheck(true);
            checkedKingCells.Add(cell);
        }
    }

    private void ClearCheck()
    {
        foreach (var cell in checkedKingCells)
            cell.SetCheck(false);

        checkedKingCells.Clear();
    }

    public void ResetGame()
    {
        ClearCheck();
        CurrentColor = ChessPiece.PieceColor.White;
        State = GameState.Playing;
        UpdateStatusText();
    }

    private void UpdateGameState()
    {
        if (HasAnyAllowedMove(CurrentColor))
            return;

        State = checkedKingCells.Count > 0 ? GameState.Checkmate : GameState.Stalemate;
    }

    private bool HasAnyAllowedMove(ChessPiece.PieceColor color)
    {
        for (int x = 0; x < board.Rows; ++x)
        {
            for (int y = 0; y < board.Columns; ++y)
            {
                ChessPiece piece = board.GetCell(x, y).Piece;

                if (piece != null && piece.Color == color
                    && moveCalculator.CalculateAllowedMoves(piece).Count > 0)
                {
                    return true;
                }
            }
        }

        return false;
    }

    private void UpdateStatusText()
    {
        if (statusText != null)
            statusText.text = GetStatusText();
    }

    private string GetStatusText()
    {
        bool isWhite = CurrentColor == ChessPiece.PieceColor.White;

        switch (State)
        {
            case GameState.Checkmate:
                return $"Checkmate. {(isWhite ? "Black" : "White")} won";

            case GameState.Stalemate:
                return "Stalemate. Draw";

            default:
                string turn = isWhite ? "White to move" : "Black to move";
                return checkedKingCells.Count > 0
                    ? turn + " (check)"
                    : turn;
        }
    }
}