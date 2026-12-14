#ifndef SHAPE_H
#define SHAPE_H

#include <string>
#include <iostream>

// Чисто виртуальные методы (= 0) делают Shape абстрактным: объект Shape
// создать нельзя. Наследники обязаны задать формулы площади и периметра.
class Shape {
public:
    // Нужен для delete s, когда Shape* указывает на Circle:
    // сначала выполнится деструктор Circle, затем базовая часть Shape.
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual double perimeter() const = 0;
    virtual std::string name() const = 0;
    virtual std::string describe() const;
};

std::ostream& operator<<(std::ostream& os, const Shape& s);

#endif // SHAPE_H
