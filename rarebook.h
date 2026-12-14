#ifndef RAREBOOK_H
#define RAREBOOK_H
#include <string>
#include "book.h"
// public-наследование сохраняет публичный интерфейс Book: rare.title()
// доступен без повторного объявления. Приватные поля Book напрямую недоступны.
class RareBook : public Book {
public:
    RareBook(std::string title, std::string author, int year, int pages,
             double estimated_value);
    double estimatedValue() const;
    void applyDiscount(double percent);
    // В этой ветке Book::description не virtual: метод скрывает базовый.
    // Через const Book& будет выбрана именно реализация Book.
    std::string description() const;
private:
    double estimated_value_;
};
#endif // RAREBOOK_H
