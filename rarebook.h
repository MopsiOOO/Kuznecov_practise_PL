#ifndef RAREBOOK_H
#define RAREBOOK_H
#include <string>
#include "book.h"
// Расширяет Book оценочной стоимостью.
class RareBook : public Book {
public:
    // Передаёт данные книги в Book и проверяет, что оценочная стоимость неотрицательна.
    RareBook(std::string title, std::string author, int year, int pages,
             double estimated_value);
    // Возвращает текущую оценочную стоимость.
    double estimatedValue() const;
    // Проверяет, что процент от 0 до 100, и вычитает из стоимости её долю по скидке.
    void applyDiscount(double percent);
    // Формирует текстовое описание редкой книги со стоимостью.
    std::string description() const;  // Переопределение
private:
    double estimated_value_;
};
#endif // RAREBOOK_H
