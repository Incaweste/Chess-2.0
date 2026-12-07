public readonly struct PieceValue : IEquatable<PieceValue>
{
    private readonly int _units;
    internal int Units => _units;

    public PieceValue(int units)
    {
        if (units < 0)
            throw new ArgumentOutOfRangeException(nameof(units), "A piece value cannot be negative.");
        _units = units;
    }

    public static PieceValue operator +(PieceValue left, PieceValue right) =>
        new PieceValue(checked(left._units + right._units));
    public static bool operator ==(PieceValue left, PieceValue right) => left.Equals(right);
    public static bool operator !=(PieceValue left, PieceValue right) => !left.Equals(right);
    public bool Equals(PieceValue other) => _units == other._units;
    public override bool Equals(object? obj) => obj is PieceValue other && Equals(other);
    public override int GetHashCode() => _units.GetHashCode();
    public override string ToString() => _units.ToString();
}
