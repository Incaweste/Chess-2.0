# Лабораторная работа 7. Контейнеры, алгоритмы и лямбда-функции

Тема проекта: игра «Шахматы 2.0».
Ретивых Михаил Сергеевич, группа ПИ-51.

Основа C++ — завершённая C# ЛР6, включающая обе реализации. Ветка C# ЛР7 создана от готовой C++ ЛР7.

## C++

Из корня репозитория (Windows, g++ с поддержкой C++20):

```powershell
cd console/scripts
g++ -std=c++20 *.cpp -o app.exe
.\app.exe
```

## C#

Из корня репозитория (Windows, .NET SDK 10):

```powershell
dotnet build "lab work on c#/ChessApp.csproj" -c Release
dotnet run --project "lab work on c#/ChessApp.csproj" -c Release --no-build --no-restore
```

В C++ array хранит названия видов, vector — полиморфные ссылки на фигуры, list — очередь белых фигур, map — количество фигур по названию, span — первые две фигуры без копирования.
Показаны все алгоритмы задания: min/max_element, find/find_if, copy/copy_if, remove/remove_if с erase, sort, transform, any_of и views::filter/transform.
Изменяются отдельные копии контейнеров; исходный vector остаётся стабильным во время работы span и представлений.

Поисковое условие хранится в variant<string, PieceValue> и обрабатывается std::visit.
Inventory хранит фильтр в std::function, заменяет его через SetFilter() и возвращает ленивое представление GetMatching() с захватом [this].
Представление используется до изменения инвентаря или фильтра. Лямбда с захватом по ссылке не выходит за область жизни переменной.
Обобщённая лямбда выводит vector, list и span; другая обрабатывает оба варианта поиска.
Иерархия, операторы и обобщения ЛР6 сохранены.

C# использует массив, List, LinkedList, SortedDictionary и ReadOnlySpan (вид на List через CollectionsMarshal.AsSpan). LINQ реализует поиск, фильтрацию и преобразования; копии изменяются через Remove/RemoveAll и Sort.
Вместо variant используются PieceQuery, два record-наследника и switch. Фильтр хранится в Func<T, bool>; Where захватывает this. Показано изменение захваченной переменной и отдельный неизменяемый снимок. Обобщённую лямбду заменяет обобщённый метод PrintPieces<T>.
