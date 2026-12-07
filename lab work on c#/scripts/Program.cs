Console.OutputEncoding = System.Text.Encoding.UTF8;
using IssueLog log = new IssueLog("LOG");
Pawn pawn = new Pawn();
Rook rook = new Rook(false);
PieceValue pawnValue = new PieceValue(pawn.ChessPieceValue);
PieceValue rookValue = new PieceValue(rook.ChessPieceValue);
PieceValue total = pawnValue + rookValue;
Console.WriteLine($"Values: {pawnValue} + {rookValue} = {total}");
total += pawnValue;
Console.WriteLine($"After +=: {total}");
Console.WriteLine($"Equal = {pawnValue == new PieceValue(1)}, different = {pawnValue != rookValue}");
Console.WriteLine($"Equal pieces = {pawn == pawn.Clone()}");
Console.WriteLine($"Internal units = {total.Units}");
BaseChessPiece piece = rook;
Console.WriteLine($"Base reference: {piece}");

Inventory<Pawn> pawns = new Inventory<Pawn>();
pawns.Add(pawn);
pawns.AddCopy(pawn);
Inventory<Rook> rooks = new Inventory<Rook>();
rooks.Add(rook);
rooks.AddCopy(rook);
Console.WriteLine($"Inventory counts: {pawns.GetPieces().Count}, {rooks.GetPieces().Count}");
Console.WriteLine($"Find by name: {pawns.Find("Pawn")}");
Console.WriteLine($"Find by value: {rooks.Find(new PieceValue(5))}");
Console.WriteLine($"Inventory totals: {pawns.GetTotalValue()}, {rooks.GetTotalValue()}");

int[] values = {pawn.ChessPieceValue, rook.ChessPieceValue};
double[] estimates = {1.0, 5.0};
Console.WriteLine($"Numeric totals: {PieceCalculations.SumValues<int>(values)}, {PieceCalculations.SumValues<double>(estimates)}");
// PieceCalculations.SumValues<string>(new[] {"Pawn", "Rook"}); // INumber<T> rejects strings.
// Inventory<int> invalidInventory; // BaseChessPiece constraint rejects int.
