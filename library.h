#ifndef LIBRARY_H
#define LIBRARY_H

#include <string>
#include <vector>
#include <iostream>
#include "book.h"

class Library {
public:
    Library();
    // Library владеет копиями Book в vector. Изменение переданного оригинала
    // после add не меняет сохранённую книгу.
    void add(const Book& book);
    // id здесь — индекс с нуля, а не постоянный идентификатор. После erase
    // последующие книги смещаются влево; неверный индекс молча игнорируется.
    void remove(int id);
    size_t size() const;

    void printReverse(std::ostream& os) const;
    Book first() const;

    void sortByYear(bool ascending = true);
    void sortByPages();
    void sortByTitle();

    int findByTitle(const std::string& title) const;
    Library findByAuthor(const std::string& author) const;
    Library findByYearRange(int from, int to) const;
    std::size_t countAvailable() const;

    void removeByAuthor(const std::string& author);
    void removeUnavailable();

    friend std::ostream& operator<<(std::ostream& os, const Library& lib);
private:
    std::vector<Book> books_;
};

#endif // LIBRARY_H
