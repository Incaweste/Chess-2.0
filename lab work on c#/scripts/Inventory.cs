public class Inventory<T> where T : BaseChessPiece
{
    private readonly List<T> _pieces = new List<T>();
    private Func<T, bool> _filter = piece => true;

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

    public T? Find(string name) => _pieces.FirstOrDefault(piece => piece.Name == name && _filter(piece));
    public T? Find(PieceValue value) =>
        _pieces.FirstOrDefault(piece => new PieceValue(piece.ChessPieceValue) == value && _filter(piece));
    public IReadOnlyList<T> GetPieces() => _pieces;
    public void SetFilter(Func<T, bool> filter)
    {
        if (filter is null)
            throw new ArgumentNullException(nameof(filter));
        _filter = filter;
    }

    public IEnumerable<T> GetMatching() => _pieces.Where(piece => this._filter(piece));

    public PieceValue GetTotalValue() => _pieces.Aggregate(new PieceValue(),
        (total, piece) => total + new PieceValue(piece.ChessPieceValue));
}
