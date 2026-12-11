#ifndef CIRCLE_H
#define CIRCLE_H

#include "shape.h"

// Круг с заданным радиусом.
class Circle : public Shape {
public:
    // Сохраняет радиус круга.
    Circle(double radius);
    // Печатает сообщение при уничтожении экземпляра круга.
    ~Circle();
    // Вычисляет площадь круга по формуле πr².
    double area() const override;
    // Вычисляет длину окружности по формуле 2πr.
    double perimeter() const override;
    // Возвращает название типа фигуры.
    std::string name() const override;
private:
    double radius_;
};

#endif // CIRCLE_H
