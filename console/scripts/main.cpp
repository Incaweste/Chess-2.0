#include <array>
#include <fcntl.h>
#include <io.h>
#include <memory>
#include "Pawn.h"
#include "Rook.h"
#include "Inventory.h"
#include "PieceCalculations.h"

int main()
{
    _setmode(_fileno(stdout), _O_U16TEXT);
    auto pawn = std::make_shared<Pawn>();
    auto rook = std::make_shared<Rook>(false);
    PieceValue pawnValue(pawn->GetChessPieceValue());
    PieceValue rookValue(rook->GetChessPieceValue());
    PieceValue total = pawnValue + rookValue;
    std::wcout << L"Values: " << pawnValue << L" + " << rookValue << L" = " << total << std::endl;
    total += pawnValue;
    std::wcout << L"After +=: " << total << std::endl;
    std::wcout << L"Equal = " << (pawnValue == PieceValue(1))
        << L", less = " << (pawnValue < rookValue) << std::endl;
    const BaseChessPiece& piece = *rook;
    std::wcout << L"Base reference: " << piece << std::endl;

    Inventory<Pawn> pawns;
    pawns.Add(pawn);
    pawns.AddCopy(*pawn);
    Inventory<Rook> rooks;
    rooks.Add(rook);
    rooks.AddCopy(*rook);
    std::wcout << L"Inventory counts: " << pawns.GetPieces().size() << L", " << rooks.GetPieces().size() << std::endl;
    std::wcout << L"Find by name: " << *pawns.Find("Pawn") << std::endl;
    std::wcout << L"Find by value: " << *rooks.Find(PieceValue(5)) << std::endl;
    std::wcout << L"Inventory totals: " << pawns.GetTotalValue() << L", " << rooks.GetTotalValue() << std::endl;

    std::array<int, 2> values{pawn->GetChessPieceValue(), rook->GetChessPieceValue()};
    std::array<double, 2> estimates{1.0, 5.0};
    std::wcout << L"Numeric totals: " << SumValues<int>(values) << L", " << SumValues<double>(estimates) << std::endl;
    // SumValues<std::string>(std::array<std::string, 2>{"Pawn", "Rook"}); // PieceNumber rejects strings.
    // Inventory<int> invalidInventory; // std::derived_from rejects int.
    return 0;
}
