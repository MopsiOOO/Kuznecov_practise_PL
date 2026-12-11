#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "shape.h"

// Прямоугольник с заданной шириной и высотой.
class Rectangle : public Shape {
public:
    // Сохраняет ширину и высоту прямоугольника.
    Rectangle(double width, double height);
    // Вычисляет площадь как произведение ширины и высоты.
    double area() const override;
    // Удваивает сумму ширины и высоты.
    double perimeter() const override;
    // Возвращает название типа фигуры.
    std::string name() const override;
private:
    double width_, height_;
};

#endif // RECTANGLE_H
