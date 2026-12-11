#include <iostream>

#include "book.h"
#include "ebook.h"

// Вызывает виртуальный description() через ссылку на Book.
void print_description(const Book& book) {
    std::cout << book.description() << std::endl;
}

// Показывает полиморфный вывод описаний обычной и электронной книг.
int main() {
    Book b("1984", "George Orwell", 1949, 328);
    Ebook eb("1984", "George Orwell", 1949, 328, "http://example.com/1984");

    // Один вызов работает с Book и Ebook благодаря виртуальному методу.
    print_description(b);
    print_description(eb);

    return 0;
}
