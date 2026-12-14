# Практика 9. Как алгоритмы STL работают с книгами

Файлы: [library.h](library.h) — интерфейс,
[library.cpp](library.cpp) — алгоритмы,
[book_comparators.h](book_comparators.h) — функторы,
[main.cpp](main.cpp) — последовательная демонстрация.
Book и хранение std::vector<Book> продолжают
[практику 8](https://github.com/MopsiOOO/Kuznecov_practise_PL/blob/practise-8/README.md).

## 1. Диапазон и итератор

Алгоритмы получают [books_.begin(), books_.end()).
begin указывает на первый элемент; end — позиция за последним.
Правый конец не входит в диапазон, его нельзя разыменовывать.
У пустого vector begin == end.

Итератор можно разыменовать через *it, получив Book.
Запись it->description() обращается к методу этого объекта.
printReverse использует rbegin и rend: обход идёт от последней книги
к первой. Расположение элементов при этом не меняется.

first() сначала проверяет empty(), затем возвращает *begin().
Возвращаемый тип Book означает копию. Изменение этой копии
не меняет первый элемент Library. Для пустой библиотеки бросается
out_of_range: это проверяется отдельным try/catch в main.

## 2. Как sort понимает нужный порядок

Компаратор отвечает на вопрос: «должна ли a стоять раньше b?».
Для возрастания года это a.year() < b.year(), для убывания — >.
Сравнение строгое: для равных годов оба направления должны дать false.
Использовать <= как условие порядка нельзя.

В sortByYear компаратор задан лямбдой:

```cpp
[ascending](const Book& a, const Book& b) {
    return ascending ? a.year() < b.year() : a.year() > b.year();
}
```

[ascending] сохраняет копию флага в объекте лямбды.
Параметры const Book& читают сравниваемые книги без копирования.
sortByYear() использует значение по умолчанию true.

В sortByPages передаётся CompareByPages().
Это объект класса с operator(): его можно вызвать как cmp(a,b).
Класс CompareByYear также определён в заголовке как альтернативный пример,
но текущий sortByYear его не использует.

sortByTitle сравнивает строки через <. Это лексикографическое сравнение
std::string с учётом регистра, без правил русской локали.
std::sort переставляет сам vector и не сохраняет гарантированно
прежний порядок элементов с одинаковым ключом.

## 3. Поиск одного и нескольких совпадений

| Метод | Результат |
|---|---|
| findByTitle(title) | Индекс первого совпадения или -1 |
| findByAuthor(author) | Новая Library с копиями всех совпадений |
| findByYearRange(from,to) | Новая Library с копиями книг включительного диапазона |
| countAvailable() | Число книг, у которых isAvailable() вернул true |

findByTitle вызывает find_if с условием b.title() == title.
Если возвращён end, совпадения нет. Иначе distance(begin,it)
вычисляет индекс в текущем порядке. После следующей сортировки
тот же индекс может относиться к другой книге.

findByAuthor повторяет find_if от текущего итератора до end.
После добавления совпадения выполняется ++it.
Без этого поиск снова находил бы ту же книгу и цикл не продвигался бы.

findByYearRange использует copy_if и back_inserter(result.books_).
Первый выбирает подходящие элементы, второй добавляет копии через push_back.
Поэтому пустой результирующий vector не нужно заранее расширять.
При from > to условие не выполнится ни для одной книги и результат будет пустым.

Захваты [title], [author], [from,to] копируют критерии в лямбду.
Это позволяет обращаться к значениям из её тела.
Поиск точный: регистр, пробелы и полное написание автора учитываются.

## 4. Почему remove_if требуется вместе с erase

```cpp
auto it = std::remove_if(books_.begin(), books_.end(),
                         [author](const Book& b) { return b.author() == author; });
books_.erase(it, books_.end());
```

remove_if сдвигает сохраняемые элементы в начало и возвращает
новый логический конец. size() на этом этапе ещё не меняется.
Хвост содержит действительные объекты с неопределённым для этой цели
содержимым; использовать их как результат фильтрации нельзя.
erase уничтожает весь хвост и уменьшает размер vector.

Пример: [Dune, 1984, Animal Farm, The Hobbit].
После удаления автора George Orwell сохранённая часть —
[Dune, The Hobbit]. remove_if вернёт позицию с индексом 2,
а erase удалит диапазон от неё до прежнего end.

В removeUnavailable условие — !b.isAvailable():
под удаление попадают именно выданные книги.
Если совпадений нет, remove_if вернёт прежний end,
а erase(end,end) ничего не сделает.

## 5. Проследим main.cpp

Исходный порядок:
Dune, 1984, War and Peace, Animal Farm, The Hobbit, Foundation.

| Шаг | Что должно получиться |
|---|---|
| printReverse | Foundation, The Hobbit, Animal Farm, War and Peace, 1984, Dune |
| sortByYear(true) | War and Peace, The Hobbit, Animal Farm, 1984, Foundation, Dune |
| sortByPages | Animal Farm, Foundation, The Hobbit, 1984, Dune, War and Peace |
| sortByTitle | 1984, Animal Farm, Dune, Foundation, The Hobbit, War and Peace |
| sortByYear(false) перед поиском | Dune, Foundation, 1984, Animal Farm, The Hobbit, War and Peace |

Поэтому findByTitle("1984") даёт 2, а поиск Unknown Book — -1.
Автор George Orwell найден дважды.
Диапазон 1900..1950 включает 1984, Animal Farm и The Hobbit.

Затем добавляется копия уже выданной Solaris: всего 7 книг, доступны 6.
removeByAuthor удаляет две книги Оруэлла: остаётся 5.
removeUnavailable удаляет Solaris: остаётся 4.
Удаление несуществующего автора оставляет размер 4.

Общий Book хранит фиксированную верхнюю границу года 2025
и допускает конструктор по умолчанию без проверки данных.
Эти особенности базовой модели не исправляются алгоритмами Library.

## Сборка и запуск

```bash
g++ -std=c++17 -Wall -Wextra book.cpp library.cpp main.cpp -o practice
./practice
```

В PowerShell: `.\practice.exe`. Требуется компилятор C++17.
