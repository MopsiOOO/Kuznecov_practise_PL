#ifndef LIBRARY_H
#define LIBRARY_H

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
    friend std::ostream& operator<<(std::ostream& os, const Library& lib);
private:
    std::vector<Book> books_;
};

#endif // LIBRARY_H
