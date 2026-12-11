#ifndef SHAPE_H
#define SHAPE_H

#include <string>
#include <iostream>

// Абстрактный интерфейс для площади, периметра и названия фигуры.
class Shape {
public:
    // Виртуальный деструктор позволяет удалить фигуру через указатель Shape*.
    virtual ~Shape() = default;
    // Даёт общий интерфейс расчёта площади для всех фигур.
    virtual double area() const = 0;
    // Даёт общий интерфейс расчёта периметра для всех фигур.
    virtual double perimeter() const = 0;
    // Возвращает название типа фигуры.
    virtual std::string name() const = 0;
    // Собирает название, площадь и периметр фигуры в строку.
    virtual std::string describe() const;
};

// Выводит описание фигуры в переданный поток.
std::ostream& operator<<(std::ostream& os, const Shape& s);

#endif // SHAPE_H
