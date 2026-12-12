using System.Collections.Generic;
using UnityEngine;

public class BuildChessboard : MonoBehaviour
{
    private List<GameObject> pieces = new List<GameObject>();

    private Chessboard board;


    private void Awake()
    {
        board = GetComponent<Chessboard>();

        board.SetCells(BuildCells(board));
        PlacePieces(board);
    }

    private Cell[,] BuildCells(Chessboard board)
    {
        var cells = new Cell[board.Rows, board.Columns];

        for (int x = 0; x < board.Rows; ++x)
        {
            for (int y = 0; y < board.Columns; ++y)
            {
                var coordinates = new Vector2Int(x, y);

                var cellObject = new GameObject();
                cellObject.transform.SetParent(board.transform, false);
                cellObject.transform.localPosition = board.GetCellLocalPosition(coordinates);

                var cell = cellObject.AddComponent<Cell>();
                cell.Init(coordinates, board.GetNotation(coordinates));

                cells[x, y] = cell;
            }
        }

        return cells;
    }

    private void PlacePieces(Chessboard board)
    {
        foreach (var placement in board.GetStartingPieces())
        {
            var pieceObject = new GameObject();
            pieceObject.transform.SetParent(board.transform, false);

            var piece = pieceObject.AddComponent<ChessPiece>();
            piece.Init(placement.Type, placement.Color, board.GetPieceSprite(placement.Type, placement.Color));
            piece.PlaceOn(board.GetCell(placement.Coordinates.x, placement.Coordinates.y));
            
            pieces.Add(pieceObject);
        }
    }

    public void ReplacePieces()
    {
        for (int x = 0; x < board.Rows; ++x)
        {
            for (int y = 0; y < board.Columns; ++y)
                board.GetCell(x, y).Piece = null;
        }

        foreach (GameObject piece in pieces)
            Destroy(piece);

        pieces.Clear();

        PlacePieces(board);
    }
}