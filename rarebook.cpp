#include "rarebook.h"
#include <stdexcept>
#include <string>
// Передаёт данные книги в Book и проверяет, что оценочная стоимость неотрицательна.
RareBook::RareBook(std::string title, std::string author, int year, int pages,
                   double estimated_value)
    : Book(title, author, year, pages), estimated_value_(estimated_value) {
    if (estimated_value_ < 0) {
        throw std::invalid_argument("Estimated value cannot be negative");
    }
}
// Возвращает текущую оценочную стоимость.
double RareBook::estimatedValue() const {
    return estimated_value_;
}
// Проверяет, что процент от 0 до 100, и вычитает из стоимости её долю по скидке.
void RareBook::applyDiscount(double percent) {
    if (percent < 0 || percent > 100) {
        throw std::invalid_argument("Discount percent must be between 0 and 100");
    }
    estimated_value_ -= estimated_value_ * percent / 100.0;
}
// Формирует текстовое описание редкой книги со стоимостью.
std::string RareBook::description() const {
    return Book::description() + " [Estimated value: $"
           + std::to_string(estimated_value_) + "]";
}
