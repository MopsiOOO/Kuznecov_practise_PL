#ifndef BOOK_COMPARATORS_H
#define BOOK_COMPARATORS_H

#include "book.h"

// operator() позволяет вызывать экземпляр класса как функцию cmp(a,b).
// true означает, что a должен стоять раньше b. Строгий < даёт false для равных.
class CompareByPages {
public:
    bool operator()(const Book& a, const Book& b) const {
        return a.pages() < b.pages();
    }
};

// Флаг направления хранится в объекте функтора. Это альтернативный пример:
// текущий Library::sortByYear использует лямбду и этот класс не вызывает.
class CompareByYear {
public:
    CompareByYear(bool ascending) : ascending_(ascending) {}
    bool operator()(const Book& a, const Book& b) const {
        return ascending_ ? a.year() < b.year() : a.year() > b.year();
    }
private:
    bool ascending_;
};

#endif // BOOK_COMPARATORS_H
