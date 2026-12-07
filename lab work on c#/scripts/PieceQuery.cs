public abstract record PieceQuery;
public sealed record PieceNameQuery(string Name) : PieceQuery;
public sealed record PieceValueQuery(PieceValue Value) : PieceQuery;
