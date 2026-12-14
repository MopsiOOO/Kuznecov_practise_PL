#include "shape.h"

// Общая сборка строки остаётся в Shape, а name/area/perimeter выбираются
// виртуально по реальному типу фигуры, например Triangle.
std::string Shape::describe() const {
    return name() + ": area = " + std::to_string(area())
        + ", perimeter = " + std::to_string(perimeter());
}
std::ostream& operator<<(std::ostream& os, const Shape& s) {
    os << s.describe();
    return os;
}
