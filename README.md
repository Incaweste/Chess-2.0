# Лабораторная работа 6. Статический полиморфизм

Тема проекта: игра «Шахматы 2.0».
Ретивых Михаил Сергеевич, группа ПИ-51.

Основа C++ — готовая ветка C# ЛР5, включающая обе реализации. Ветка C# ЛР6 создана от завершённой C++ ЛР6.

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

В C++ `PieceValue` реализует +, +=, == и <=>. Дружественный operator<< читает закрытую ценность; вывод BaseChessPiece вызывает виртуальный Describe().
`Inventory<T>` ограничен наследниками BaseChessPiece: Find перегружен для названия и ценности, AddCopy<U> имеет собственный параметр шаблона.
`SumValues<T>` принимает целые и вещественные типы, кроме bool; ограничения заданы концептами. Примеры запрещённых типов закомментированы в main.cpp.
Шаблоны C++ целиком находятся в заголовочных файлах.

В C# PieceValue реализует + и == / !=; += использует +. Операторы равенства BaseChessPiece вызывают Equals из ЛР4. Поле Units доступно через internal в пределах сборки — это ближайший аналог friend.
Inventory<T> ограничен BaseChessPiece; AddCopy<TPiece> — обобщённый метод с отдельным параметром. SumValues<T> ограничен INumber<T> (.NET 7+). Примеры недопустимых типов закомментированы в Program.cs.
