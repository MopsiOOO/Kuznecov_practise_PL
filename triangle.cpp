#include "triangle.h"

#include <cmath>

// Сохраняет длины трёх сторон треугольника.
Triangle::Triangle(double a, double b, double c)
    : a_(a)
    , b_(b)
    , c_(c)
{
}
// Вычисляет площадь по формуле Герона через полупериметр.
double Triangle::area() const {
    const double p = perimeter() / 2.0;
    return std::sqrt(p * (p - a_) * (p - b_) * (p - c_));
}
// Складывает длины трёх сторон.
double Triangle::perimeter() const {
    return a_ + b_ + c_;
}
// Возвращает название типа фигуры.
std::string Triangle::name() const {
    return "Triangle";
}
