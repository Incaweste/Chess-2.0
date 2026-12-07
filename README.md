# Лабораторная работа 6. Статический полиморфизм

Тема проекта: игра «Шахматы 2.0».
Ретивых Михаил Сергеевич, группа ПИ-51.

Основа C++ — готовая ветка C# ЛР5, включающая обе реализации.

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
Шаблоны целиком находятся в заголовочных файлах. Часть C# пока сохранена из ЛР5.
