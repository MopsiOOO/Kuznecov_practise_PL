# Практические работы по C++

Коллекция практических работ по C++: классы, наследование, полиморфизм,
перегрузка операторов и стандартные контейнеры. Тематика проекта — книги,
библиотека и геометрические фигуры.

Каждая практическая находится в отдельной ветке. Откройте ветку, чтобы
увидеть её исходный код и разбор в README: устройство классов, ход выполнения,
примеры значений и ограничения конкретной реализации. Комментарии рядом с кодом
поясняют важные механизмы: передачу параметров, выбор перегрузок, виртуальные
вызовы и алгоритмы контейнеров.

## Ветки и темы

| Ветка | Тема | Файлы реализации |
|---|---|---|
| [practise-1](https://github.com/MopsiOOO/Kuznecov_practise_PL/blob/practise-1/README.md) | Практика 1: класс `Book`, конструктор, валидация данных через исключения | `book.cpp` |
| [practise-2](https://github.com/MopsiOOO/Kuznecov_practise_PL/blob/practise-2/README.md) | Геттеры/сеттеры, свободные функции `formatBookInfo`, `isClassic` | `book.cpp` |
| [practise-3](https://github.com/MopsiOOO/Kuznecov_practise_PL/blob/practise-3/README.md) | Передача объектов по значению, ссылке и указателю | `book.cpp` |
| [practise-4](https://github.com/MopsiOOO/Kuznecov_practise_PL/blob/practise-4/README.md) | Наследование: класс `RareBook` от `Book` | `book.cpp`, `rarebook.cpp` |
| [practise-5](https://github.com/MopsiOOO/Kuznecov_practise_PL/blob/practise-5/README.md) | Полиморфизм: класс `Ebook`, виртуальные методы, `override` | `book.cpp`, `ebook.cpp`, `rarebook.cpp` |
| [practise-6](https://github.com/MopsiOOO/Kuznecov_practise_PL/blob/practise-6/README.md) | Класс `Vector2D`: перегрузка методов и операторов | `vector2d.cpp` |
| [practise-7](https://github.com/MopsiOOO/Kuznecov_practise_PL/blob/practise-7/README.md) | Абстрактные классы: `Shape` → `Circle`, `Rectangle`, `Triangle`; `Vector3D` | `shape.cpp`, `circle.cpp`, `rectangle.cpp`, `triangle.cpp`, `vector2d.cpp`, `vector3d.cpp` |
| [practise-8](https://github.com/MopsiOOO/Kuznecov_practise_PL/blob/practise-8/README.md) | `std::array` и `std::vector`: класс `Library` с динамическим хранилищем | `book.cpp`, `library.cpp` |
| [practise-9](https://github.com/MopsiOOO/Kuznecov_practise_PL/blob/practise-9/README.md) | Алгоритмы STL: сортировка, поиск и удаление по условию в `Library` | `book.cpp`, `library.cpp` |

## Проверки

Workflow **Build and Run** из `main` собирает и запускает ветки,
перечисленные в его matrix: `main` и `practise-2`…`practise-9`.
В `practise-1` есть собственный **Practice 1 CI**: сборка и тесты текущего
коммита на Ubuntu и Windows. В ветках 2–9 собственных workflow нет;
один пуш в такую ветку сам по себе не запускает workflow из `main`.

Для ветки `main` дополнительно есть unit-тесты класса `Book`
(`tests/test_book.cpp`): workflow **Tests** собирает их, запускает и
показывает вывод в логах. Тесты печатают строки `[PASS]`; при ошибке
программа завершается ненулевым кодом, и workflow отмечается как
неуспешный. Запуск вручную:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic book.cpp tests/test_book.cpp -o book_tests
./book_tests
```

## Как скачать и запустить проект

### 1. Установите инструменты

- **Windows:** установите Visual Studio Community с компонентом «Разработка
  классических приложений на C++» (включает компилятор MSVC) либо
  MinGW-w64 (`g++`).
- **Linux:** установите `g++` из менеджера пакетов, например
  `sudo apt install g++`.
- **macOS:** установите компилятор командой `xcode-select --install`
  (работает и `clang++`).

### 2. Склонируйте репозиторий

```bash
git clone https://github.com/MopsiOOO/Kuznecov_practise_PL.git
cd Kuznecov_practise_PL
git switch practise-8
```

Вместо `practise-8` укажите нужную ветку. Ветка `main` содержит этот обзор;
исходники практических находятся в соответствующих ветках.

### 3. Соберите и запустите из терминала

Для каждой практической берите `main.cpp` и файлы реализации из таблицы
«Ветки и темы»:

```bash
# Например, practise-8
g++ -std=c++17 -Wall -Wextra book.cpp library.cpp main.cpp -o practice
./practice
```

На Windows в PowerShell запустите `.\practice.exe`. Если команда `g++`
не найдена, сначала установите компилятор и перезапустите терминал.

### 4. Запуск в VS Code

1. Выберите **Файл → Открыть папку** и откройте папку репозитория.
2. Убедитесь, что выбрана нужная ветка (её имя видно в левом нижнем углу).
3. Откройте встроенный терминал (**Терминал → Создать терминал**) и
   выполните команду сборки из пункта 3.

### 5. Запуск в Visual Studio (Windows)

1. Создайте **Консольное приложение** на C++.
2. Через правый клик на **Исходные файлы → Добавить → Существующий элемент**
   добавьте `.cpp`-файлы выбранной практической, заголовки `.h` — в
   **Файлы заголовков**.
3. Нажмите **Отладка → Запуск без отладки** (`Ctrl+F5`).

### 6. Запуск в Xcode (macOS)

1. Создайте проект **macOS → Command Line Tool** с языком **C++**.
2. Добавьте в него `.cpp`- и `.h`-файлы выбранной практической.
3. В **Build Settings → C++ Language Dialect** выберите **C++17**.
4. Запустите проект кнопкой ▶ или `⌘R`.
