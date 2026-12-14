#include "rarebook.h"
#include <stdexcept>
#include <string>
// Сначала конструируется базовая часть Book и проверяет общие данные.
// Затем создаётся estimated_value_; тело конструктора проверяет стоимость.
RareBook::RareBook(std::string title, std::string author, int year, int pages,
                   double estimated_value)
    : Book(title, author, year, pages), estimated_value_(estimated_value) {
    if (estimated_value_ < 0) {
        throw std::invalid_argument("Estimated value cannot be negative");
    }
}
double RareBook::estimatedValue() const {
    return estimated_value_;
}
// Сначала отклоняем процент вне 0..100. Затем вычитаем долю текущей цены:
// 15000 - 15000 * 10 / 100 = 13500. Повторная скидка считается уже от 13500.
void RareBook::applyDiscount(double percent) {
    if (percent < 0 || percent > 100) {
        throw std::invalid_argument("Discount percent must be between 0 and 100");
    }
    estimated_value_ -= estimated_value_ * percent / 100.0;
}
// Квалификатор Book:: явно выбирает базовую реализацию. Без него вызов
// description() внутри этого метода снова вызвал бы этот же метод.
std::string RareBook::description() const {
    return Book::description() + " [Estimated value: $"
           + std::to_string(estimated_value_) + "]";
}
