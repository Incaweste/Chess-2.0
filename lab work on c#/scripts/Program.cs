using System.Runtime.InteropServices;

Console.OutputEncoding = System.Text.Encoding.UTF8;
using IssueLog log = new IssueLog("LOG");

static void PrintPieces<T>(IEnumerable<T> range) where T : BaseChessPiece
{
    Console.WriteLine(string.Join(" ", range.Select(piece => piece.Name)));
}

string[] names = {"Pawn", "Rook"};
List<BaseChessPiece> pieces = new List<BaseChessPiece> {
    new Rook(false), new Pawn(), new Pawn(false), new Rook()
};
Console.WriteLine($"Min/max: {pieces.MinBy(piece => piece.ChessPieceValue)!.Name}/{pieces.MaxBy(piece => piece.ChessPieceValue)!.Name}");
Console.WriteLine($"Find Rook = {Array.IndexOf(names, "Rook") >= 0}");
BaseChessPiece? firstWhite = pieces.Find(piece => piece.IsWhitePiece);
Console.WriteLine($"Find white: {firstWhite?.Name}");

List<BaseChessPiece> copied = pieces.ToList();
LinkedList<BaseChessPiece> queue = new LinkedList<BaseChessPiece>(pieces.Where(piece => piece.IsWhitePiece));
SortedDictionary<string, int> counts = new SortedDictionary<string, int>(StringComparer.Ordinal);
pieces.ForEach(piece => {
    counts.TryGetValue(piece.Name, out int count);
    counts[piece.Name] = count + 1;
});
ReadOnlySpan<BaseChessPiece> preview = CollectionsMarshal.AsSpan(pieces).Slice(0, 2);
Console.WriteLine($"Containers: array={names.Length}, vector={pieces.Count}, list={queue.Count}, map={counts.Count}, span={preview.Length}");
Console.Write("Queue: "); PrintPieces(queue);
Console.WriteLine($"Preview: {preview[0].Name} {preview[1].Name}");
Console.WriteLine($"Counts: Pawn={counts["Pawn"]}, Rook={counts["Rook"]}");

List<string> catalog = new List<string>(names);
catalog.Remove("Rook");
copied.RemoveAll(piece => !piece.IsWhitePiece);
copied.Sort((left, right) => left.ChessPieceValue.CompareTo(right.ChessPieceValue));
Console.WriteLine($"After remove: catalog={catalog.Count}, white={copied.Count}");
Console.Write("Sorted white: "); PrintPieces(copied);

List<int> values = pieces.Select(piece => piece.ChessPieceValue).ToList();
Console.WriteLine($"Transformed total: {values.Sum()}");
IEnumerable<string> lazyNames = pieces.Select(piece => piece.Name);
Console.WriteLine("Lazy names: " + string.Join(" ", lazyNames));
Console.WriteLine($"Any black = {pieces.Any(piece => !piece.IsWhitePiece)}");
queue.RemoveFirst();
Console.WriteLine($"Queue after pop: {queue.Count}");

int limit = 1;
int snapshot = limit;
Func<BaseChessPiece, bool> frozen = piece => piece.ChessPieceValue <= snapshot;
Func<BaseChessPiece, bool> live = piece => piece.ChessPieceValue <= limit;
limit = 5;
Console.WriteLine($"Capture: snapshot={frozen(pieces[0])}, variable={live(pieces[0])}");

Inventory<BaseChessPiece> inventory = new Inventory<BaseChessPiece>();
pieces.ForEach(piece => inventory.Add(piece));
BaseChessPiece? FindQuery(PieceQuery query) => query switch {
    PieceNameQuery byName => inventory.Find(byName.Name),
    PieceValueQuery byValue => inventory.Find(byValue.Value),
    _ => throw new ArgumentException("Unknown piece query.", nameof(query))
};
Console.WriteLine($"Query by name: {FindQuery(new PieceNameQuery("Pawn"))}");
Console.WriteLine($"Query by value: {FindQuery(new PieceValueQuery(new PieceValue(5)))}");

inventory.SetFilter(piece => piece.IsWhitePiece);
Console.Write("White filter: "); PrintPieces(inventory.GetMatching());
inventory.SetFilter(piece => piece.ChessPieceValue <= 1);
Console.Write("Cheap filter: "); PrintPieces(inventory.GetMatching());
