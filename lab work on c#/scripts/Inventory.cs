public class Inventory<T> where T : BaseChessPiece
{
    private readonly List<T> _pieces = new List<T>();

    public void Add(T piece)
    {
        if (piece is null)
            throw new ArgumentNullException(nameof(piece));
        _pieces.Add(piece);
    }

    public void AddCopy<TPiece>(TPiece piece) where TPiece : T
    {
        if (piece is null)
            throw new ArgumentNullException(nameof(piece));
        Add((T)piece.Clone());
    }

    public T? Find(string name) => _pieces.FirstOrDefault(piece => piece.Name == name);
    public T? Find(PieceValue value) =>
        _pieces.FirstOrDefault(piece => new PieceValue(piece.ChessPieceValue) == value);
    public IReadOnlyList<T> GetPieces() => _pieces;
    public PieceValue GetTotalValue() => _pieces.Aggregate(new PieceValue(),
        (total, piece) => total + new PieceValue(piece.ChessPieceValue));
}
