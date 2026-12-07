#include <algorithm>
#include <array>
#include <fcntl.h>
#include <io.h>
#include <iterator>
#include <list>
#include <map>
#include <ranges>
#include <span>
#include <vector>
#include <variant>
#include "Inventory.h"
#include "Pawn.h"
#include "PieceCalculations.h"
#include "Rook.h"

int main()
{
    _setmode(_fileno(stdout), _O_U16TEXT);
    std::array<std::string, 2> names{"Pawn", "Rook"};
    std::vector<std::shared_ptr<BaseChessPiece>> pieces{
        std::make_shared<Rook>(false), std::make_shared<Pawn>(),
        std::make_shared<Pawn>(false), std::make_shared<Rook>()};
    auto printPieces = [](auto&& range) {
        std::ranges::for_each(range, [](const auto& piece) { std::wcout << piece->GetName().c_str() << L' '; });
        std::wcout << std::endl;
    };

    auto byValue = [](const auto& left, const auto& right) {
        return left->GetChessPieceValue() < right->GetChessPieceValue();
    };
    std::wcout << L"Min/max: " << (*std::min_element(pieces.begin(), pieces.end(), byValue))->GetName().c_str()
        << L"/" << (*std::max_element(pieces.begin(), pieces.end(), byValue))->GetName().c_str() << std::endl;
    std::wcout << L"Find Rook = " << (std::find(names.begin(), names.end(), "Rook") != names.end()) << std::endl;
    auto firstWhite = std::find_if(pieces.begin(), pieces.end(), [](const auto& piece) { return piece->GetIsWhitePiece(); });
    std::wcout << L"Find white: " << (*firstWhite)->GetName().c_str() << std::endl;

    std::vector<std::shared_ptr<BaseChessPiece>> copied;
    std::copy(pieces.begin(), pieces.end(), std::back_inserter(copied));
    std::list<std::shared_ptr<BaseChessPiece>> queue;
    std::copy_if(pieces.begin(), pieces.end(), std::back_inserter(queue),
        [](const auto& piece) { return piece->GetIsWhitePiece(); });
    std::map<std::string, int> counts;
    std::for_each(pieces.begin(), pieces.end(), [&counts](const auto& piece) { ++counts[piece->GetName()]; });
    std::span<const std::shared_ptr<BaseChessPiece>> preview(pieces.data(), 2);
    std::wcout << L"Containers: array=" << names.size() << L", vector=" << pieces.size()
        << L", list=" << queue.size() << L", map=" << counts.size() << L", span=" << preview.size() << std::endl;
    std::wcout << L"Queue: "; printPieces(queue);
    std::wcout << L"Preview: "; printPieces(preview);
    std::wcout << L"Counts: Pawn=" << counts.at("Pawn") << L", Rook=" << counts.at("Rook") << std::endl;

    std::vector<std::string> catalog(names.begin(), names.end());
    catalog.erase(std::remove(catalog.begin(), catalog.end(), "Rook"), catalog.end());
    copied.erase(std::remove_if(copied.begin(), copied.end(),
        [](const auto& piece) { return !piece->GetIsWhitePiece(); }), copied.end());
    std::sort(copied.begin(), copied.end(), byValue);
    std::wcout << L"After remove: catalog=" << catalog.size() << L", white=" << copied.size() << std::endl;
    std::wcout << L"Sorted white: "; printPieces(copied);

    std::vector<int> values;
    std::transform(pieces.begin(), pieces.end(), std::back_inserter(values),
        [](const auto& piece) { return piece->GetChessPieceValue(); });
    std::wcout << L"Transformed total: " << SumValues<int>(values) << std::endl;
    auto lazyNames = pieces | std::views::transform([](const auto& piece) -> const std::string& { return piece->GetName(); });
    std::wcout << L"Lazy names: ";
    std::ranges::for_each(lazyNames, [](const std::string& name) { std::wcout << name.c_str() << L' '; });
    std::wcout << std::endl;
    std::wcout << L"Any black = " << std::any_of(pieces.begin(), pieces.end(),
        [](const auto& piece) { return !piece->GetIsWhitePiece(); }) << std::endl;
    queue.pop_front();
    std::wcout << L"Queue after pop: " << queue.size() << std::endl;
    int limit = 1;
    auto frozen = [limit](const BaseChessPiece& piece) { return piece.GetChessPieceValue() <= limit; };
    auto live = [&limit](const BaseChessPiece& piece) { return piece.GetChessPieceValue() <= limit; };
    limit = 5;
    std::wcout << L"Capture: value=" << frozen(*pieces[0]) << L", reference=" << live(*pieces[0]) << std::endl;

    Inventory<BaseChessPiece> inventory;
    std::for_each(pieces.begin(), pieces.end(), [&inventory](const auto& piece) { inventory.Add(piece); });
    std::variant<std::string, PieceValue> query = std::string("Pawn");
    auto findQuery = [&inventory](const auto& key) { return inventory.Find(key); };
    std::wcout << L"Query by name: " << *std::visit(findQuery, query) << std::endl;
    query = PieceValue(5);
    std::wcout << L"Query by value: " << *std::visit(findQuery, query) << std::endl;

    inventory.SetFilter([](const BaseChessPiece& piece) { return piece.GetIsWhitePiece(); });
    std::wcout << L"White filter: "; printPieces(inventory.GetMatching());
    inventory.SetFilter([limit = 1](const BaseChessPiece& piece) { return piece.GetChessPieceValue() <= limit; });
    std::wcout << L"Cheap filter: "; printPieces(inventory.GetMatching());
    return 0;
}
