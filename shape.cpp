#include "shape.h"

// Собирает название, площадь и периметр фигуры в строку.
std::string Shape::describe() const {
    return name() + ": area = " + std::to_string(area())
        + ", perimeter = " + std::to_string(perimeter());
}
// Выводит описание фигуры в переданный поток.
std::ostream& operator<<(std::ostream& os, const Shape& s) {
    os << s.describe();
    return os;
}
