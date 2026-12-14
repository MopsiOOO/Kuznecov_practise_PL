#include <array>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "book.h"
#include "library.h"

// Параметр Book books[] преобразуется в Book*: размер массива в него не входит.
// Вызывающий код обязан передать верный size > 0; функция это не проверяет.
// sum имеет тип double, поэтому среднее сохраняет дробную часть.
double average_pages(Book books[], int size) {
    double sum = 0;
    for (int i = 0; i < size; ++i) {
        sum += books[i].pages();
    }
    return sum / size;
}
// Размер 5 является частью типа std::array. Ссылка не создаёт копию массива,
// const запрещает менять книги через этот параметр; size() берём у контейнера.
double average_pages(const std::array<Book, 5>& books) {
    double sum = 0;
    for (const Book& b : books) {
        sum += b.pages();
    }
    return sum / books.size();
}

int main() {
    Book books[5] = {
        Book("War and Peace", "Leo Tolstoy", 1869, 1225),
        Book("1984", "George Orwell", 1949, 328),
        Book("The Hobbit", "J.R.R. Tolkien", 1937, 310),
        Book("Dune", "Frank Herbert", 1965, 412),
        Book("Foundation", "Isaac Asimov", 1951, 255)
    };
    for (int i = 0; i < 5; ++i) {
        std::cout << books[i].description() << std::endl;
    }
    std::cout << "average pages (C array): " << average_pages(books, 5) << std::endl;

    std::array<Book, 5> arr_books = {
        Book("War and Peace", "Leo Tolstoy", 1869, 1225),
        Book("1984", "George Orwell", 1949, 328),
        Book("The Hobbit", "J.R.R. Tolkien", 1937, 310),
        Book("Dune", "Frank Herbert", 1965, 412),
        Book("Foundation", "Isaac Asimov", 1951, 255)
    };
    for (size_t i = 0; i < arr_books.size(); ++i) {
        std::cout << arr_books[i].description() << std::endl;
    }
    for (const auto& b : arr_books) {
        std::cout << b.description() << std::endl;
    }
    try {
        // Для пяти элементов допустимы индексы 0..4. at() проверяет границу
        // и выбрасывает out_of_range до присваивания новой книги.
        arr_books.at(7) = Book("Fake", "Nobody", 2000, 100);
    } catch (const std::out_of_range& e) {
        std::cerr << "Поймано исключение: " << e.what() << std::endl;
    }
    std::cout << "average pages (std::array): " << average_pages(arr_books) << std::endl;

    std::vector<Book> vec_books = {
        Book("War and Peace", "Leo Tolstoy", 1869, 1225),
        Book("1984", "George Orwell", 1949, 328),
        Book("The Hobbit", "J.R.R. Tolkien", 1937, 310)
    };
    std::cout << "size до push_back: " << vec_books.size() << std::endl;
    vec_books.push_back(Book("Dune", "Frank Herbert", 1965, 412));
    vec_books.push_back(Book("Foundation", "Isaac Asimov", 1951, 255));
    std::cout << "size после push_back: " << vec_books.size() << std::endl;

    std::cout << "size до pop_back: " << vec_books.size() << std::endl;
    vec_books.pop_back();
    std::cout << "size после pop_back: " << vec_books.size() << std::endl;

    vec_books.erase(vec_books.begin() + 1);
    for (const Book& b : vec_books) {
        std::cout << b.description() << std::endl;
    }

    // Сейчас осталось три книги. Рост до 5 добавит две копии Unknown;
    // последующее resize(2) уничтожит все элементы после второго.
    vec_books.resize(5, Book("Unknown", "Unknown", 2000, 100));
    std::cout << "size после resize(5): " << vec_books.size() << std::endl;
    for (const Book& b : vec_books) {
        std::cout << b.description() << std::endl;
    }
    vec_books.resize(2);
    std::cout << "size после resize(2): " << vec_books.size() << std::endl;
    for (const Book& b : vec_books) {
        std::cout << b.description() << std::endl;
    }

    Library lib;
    lib.add(Book("War and Peace", "Leo Tolstoy", 1869, 1225));
    lib.add(Book("1984", "George Orwell", 1949, 328));
    lib.add(Book("The Hobbit", "J.R.R. Tolkien", 1937, 310));
    lib.add(Book("Dune", "Frank Herbert", 1965, 412));
    std::cout << lib;
    lib.remove(1);
    std::cout << lib;
    std::cout << "lib.size() = " << lib.size() << std::endl;

    return 0;
}
