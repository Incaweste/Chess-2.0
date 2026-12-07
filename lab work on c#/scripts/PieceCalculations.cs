using System.Numerics;

public static class PieceCalculations
{
    public static T SumValues<T>(ReadOnlySpan<T> values) where T : INumber<T>
    {
        T total = T.Zero;
        foreach (T value in values)
            total += value;
        return total;
    }
}
