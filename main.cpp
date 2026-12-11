#include <iostream>
#include <stdexcept>
#include <string>

#include "book.h"
#include "library.h"

// Проверяет алгоритмы сортировки, поиска, подсчёта и удаления.
int main() {
    Library lib;
    lib.add(Book("Dune", "Frank Herbert", 1965, 412));
    lib.add(Book("1984", "George Orwell", 1949, 328));
    lib.add(Book("War and Peace", "Leo Tolstoy", 1869, 1225));
    lib.add(Book("Animal Farm", "George Orwell", 1945, 112));
    lib.add(Book("The Hobbit", "J.R.R. Tolkien", 1937, 310));
    lib.add(Book("Foundation", "Isaac Asimov", 1951, 255));

    std::cout << lib << std::endl;
    // Проверяем обратный обход и доступ к первому элементу.
    lib.printReverse(std::cout);
    std::cout << "first: " << lib.first().description() << std::endl;

    Library empty;
    try {
        empty.first();
    } catch (const std::out_of_range& e) {
        std::cerr << "Поймано исключение: " << e.what() << std::endl;
    }

    // Сортируем по году, страницам и названию, затем меняем направление сортировки.
    lib.sortByYear();
    std::cout << lib << std::endl;
    lib.sortByPages();
    std::cout << lib << std::endl;
    lib.sortByTitle();
    std::cout << lib << std::endl;

    lib.sortByYear(true);
    std::cout << lib << std::endl;
    lib.sortByYear(false);
    std::cout << lib << std::endl;

    // Проверяем поиск точного названия, автора и диапазона лет.
    std::cout << "index of 1984: " << lib.findByTitle("1984") << std::endl;
    std::cout << "index of nonexistent book: " << lib.findByTitle("Unknown Book") << std::endl;

    Library orwell = lib.findByAuthor("George Orwell");
    std::cout << orwell << std::endl;

    Library range = lib.findByYearRange(1900, 1950);
    std::cout << range << std::endl;

    // Добавляем выданную книгу для проверки подсчёта доступных книг.
    Book checkedOut("Solaris", "Stanislaw Lem", 1961, 204);
    checkedOut.checkout();
    lib.add(checkedOut);
    std::cout << "total: " << lib.size() << ", available: " << lib.countAvailable() << std::endl;

    std::cout << lib << std::endl;
    std::cout << "size: " << lib.size() << std::endl;
    // Проверяем удаление книг по автору и по состоянию выдачи.
    lib.removeByAuthor("George Orwell");
    std::cout << lib << std::endl;
    std::cout << "size: " << lib.size() << std::endl;
    lib.removeUnavailable();
    std::cout << lib << std::endl;
    std::cout << "size: " << lib.size() << std::endl;
    lib.removeByAuthor("No Such Author");
    std::cout << "size after removing nonexistent author: " << lib.size() << std::endl;

    return 0;
}
