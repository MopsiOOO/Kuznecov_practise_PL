#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "shape.h"

// Треугольник, заданный тремя сторонами.
class Triangle : public Shape {
public:
    // Сохраняет длины трёх сторон треугольника.
    Triangle(double a, double b, double c);
    // Вычисляет площадь по формуле Герона через полупериметр.
    double area() const override;
    // Складывает длины трёх сторон.
    double perimeter() const override;
    // Возвращает название типа фигуры.
    std::string name() const override;
private:
    double a_, b_, c_;
};

#endif // TRIANGLE_H
