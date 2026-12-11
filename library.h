#ifndef LIBRARY_H
#define LIBRARY_H

#include <string>
#include <vector>
#include <iostream>
#include "book.h"

// Хранит коллекцию книг в std::vector.
class Library {
public:
    // Создаёт пустую библиотеку.
    Library();
    // Добавляет копию книги в конец вектора.
    void add(const Book& book);
    // Удаляет книгу по индексу, если индекс входит в границы вектора.
    void remove(int id);
    // Возвращает количество книг в библиотеке.
    size_t size() const;

    // Выводит книги от последней к первой.
    void printReverse(std::ostream& os) const;
    // Возвращает копию первой книги. Пустая библиотека вызывает исключение.
    Book first() const;

    // Сортирует книги по году, направление задаётся параметром ascending.
    void sortByYear(bool ascending = true);
    // Сортирует книги по возрастанию числа страниц.
    void sortByPages();
    // Сортирует книги по названию в лексикографическом порядке.
    void sortByTitle();

    // Возвращает индекс первого точного совпадения названия или -1.
    int findByTitle(const std::string& title) const;
    // Собирает книги с указанным автором в новую библиотеку.
    Library findByAuthor(const std::string& author) const;
    // Собирает книги, изданные между from и to включительно.
    Library findByYearRange(int from, int to) const;
    // Считает книги, которые сейчас доступны для выдачи.
    std::size_t countAvailable() const;

    // Удаляет все книги указанного автора.
    void removeByAuthor(const std::string& author);
    // Удаляет из библиотеки все выданные книги.
    void removeUnavailable();

    // Выводит описания книг библиотеки в переданный поток.
    friend std::ostream& operator<<(std::ostream& os, const Library& lib);
private:
    std::vector<Book> books_;
};

#endif // LIBRARY_H
