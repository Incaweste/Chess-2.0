using UnityEngine;

public abstract class BaseBoard : MonoBehaviour
{
    public abstract int Rows { get; }
    public abstract int Columns { get; }
    public virtual float CellSize => 1f;

    private Cell[,] cells;

    public void SetCells(Cell[,] generatedCells)
    {
        cells = generatedCells;
    }

    public bool IsInside(int x, int y)
    {
        return x >= 0 && x < Rows && y >= 0 && y < Columns;
    }

    public Cell GetCell(int x, int y)
    {
        return IsInside(x, y) ? cells[x, y] : null;
    }

    public Cell GetCellAt(Vector3 worldPosition)
    {
        Vector3 local = transform.InverseTransformPoint(worldPosition);

        int x = Mathf.FloorToInt((Rows * CellSize / 2f - local.y) / CellSize);
        int y = Mathf.FloorToInt((local.x + Columns * CellSize / 2f) / CellSize);

        return GetCell(x, y);
    }

    public Vector3 GetCellLocalPosition(Vector2Int coordinates)
    {
        float firstX = -(Columns - 1) * CellSize / 2f;
        float firstY = (Rows - 1) * CellSize / 2f;

        float localX = firstX + coordinates.y * CellSize;
        float localY = firstY - coordinates.x * CellSize;

        return new Vector3(localX, localY, 0f);
    }

    public virtual string GetNotation(Vector2Int coordinates)
    {
        return $"{coordinates.x},{coordinates.y}";
    }
}