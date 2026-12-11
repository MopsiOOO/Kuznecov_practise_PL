#include "circle.h"

#include <cmath>
#include <iostream>

namespace {
constexpr double kPi = 3.14159265358979323846;
}

// Сохраняет радиус круга.
Circle::Circle(double radius)
    : radius_(radius)
{
}
// Печатает сообщение при уничтожении экземпляра круга.
Circle::~Circle() {
    std::cout << "Circle destroyed" << std::endl;
}
// Вычисляет площадь круга по формуле πr².
double Circle::area() const {
    return kPi * radius_ * radius_;
}
// Вычисляет длину окружности по формуле 2πr.
double Circle::perimeter() const {
    return 2.0 * kPi * radius_;
}
// Возвращает название типа фигуры.
std::string Circle::name() const {
    return "Circle";
}
