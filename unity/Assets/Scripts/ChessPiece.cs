using UnityEngine;

[RequireComponent(typeof(SpriteRenderer))]
[RequireComponent(typeof(BoxCollider2D))]
public class ChessPiece : MonoBehaviour
{
    public enum PieceType { Pawn, Knight, Bishop, Rook, Queen, King }

    public enum PieceColor { White, Black }

    private const int SortingOrder = 2;
    private const int DraggingSortingOrder = 3;

    private SpriteRenderer spriteRenderer;

    public PieceType Type { get; private set; }
    public PieceColor Color { get; private set; }
    public Cell CurrentCell { get; private set; }

    public bool HadFirstMove { get; private set; }

    public Move.RelativePosition[][] Paths { get; private set; }

    public void Init(PieceType type, PieceColor color, Sprite sprite)
    {
        Type = type;
        Color = color;
        Paths = PiecePaths.Get(type, color);
        name = $"{color}{type}";

        spriteRenderer = GetComponent<SpriteRenderer>();
        spriteRenderer.sprite = sprite;
        spriteRenderer.sortingOrder = SortingOrder;

        GetComponent<BoxCollider2D>().size = sprite.bounds.size;
    }

    public void PlaceOn(Cell cell, bool isPlayerMove = false)
    {
        if (CurrentCell != null)
            CurrentCell.Piece = null;

        CurrentCell = cell;
        cell.Piece = this;
        transform.position = cell.transform.position;

        if (isPlayerMove)
            HadFirstMove = true;
    }

    public void ReturnToCell()
    {
        transform.position = CurrentCell.transform.position;
    }

    public void SetDragging(bool isDragging)
    {
        spriteRenderer.sortingOrder = isDragging ? DraggingSortingOrder : SortingOrder;
    }
}