#ifndef BOOK_COMPARATORS_H
#define BOOK_COMPARATORS_H

#include "book.h"

// Компаратор для сортировки книг по числу страниц.
class CompareByPages {
public:
    // Сравнивает книги по числу страниц.
    bool operator()(const Book& a, const Book& b) const {
        return a.pages() < b.pages();
    }
};

// Компаратор с настраиваемым направлением сортировки по году.
class CompareByYear {
public:
    // Сохраняет направление сравнения годов.
    CompareByYear(bool ascending) : ascending_(ascending) {}
    // Сравнивает годы в сохранённом направлении.
    bool operator()(const Book& a, const Book& b) const {
        return ascending_ ? a.year() < b.year() : a.year() > b.year();
    }
private:
    bool ascending_;
};

#endif // BOOK_COMPARATORS_H
