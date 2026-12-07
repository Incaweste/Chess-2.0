#include <fcntl.h>
#include <io.h>
#include <memory>
#include "Pawn.h"
#include "Rook.h"
#include "PieceValue.h"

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
    return 0;
}
