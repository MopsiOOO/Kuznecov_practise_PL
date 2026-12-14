#ifndef VECTOR2D_H
#define VECTOR2D_H

#include <iostream>

class Vector2D {
public:
    Vector2D(double x = 0.0, double y = 0.0);
    double x() const;
    double y() const;
    double length() const;

    // Для const-объекта scale(k) создаёт результат, для обычного — меняет объект.
    // Выбор определяется const у объекта, а не тем, куда присваивается результат.
    Vector2D scale(double factor) const;
    Vector2D scale(double fx, double fy) const;
    void scale(double factor);

    // Сравнение в этой реализации идёт по длине: (3,4) == (5,0).
    // Это не проверка равенства двух координат.
    bool operator==(const Vector2D& other) const;
    bool operator!=(const Vector2D& other) const;
    bool operator<(const Vector2D& other) const;
    bool operator>(const Vector2D& other) const;
    bool operator<=(const Vector2D& other) const;
    bool operator>=(const Vector2D& other) const;

    Vector2D operator+(const Vector2D& other) const;
    Vector2D operator-(const Vector2D& other) const;
    Vector2D operator*(double factor) const;
    Vector2D operator/(double factor) const;
    Vector2D& operator+=(const Vector2D& other);
    Vector2D& operator-=(const Vector2D& other);
    Vector2D operator-() const;

    // Свободная функция нужна для записи 2.0 * v: слева стоит double.
    // friend даёт доступ к x_, y_, но не делает функцию методом Vector2D.
    friend Vector2D operator*(double factor, const Vector2D& v);

private:
    double x_;
    double y_;
};

#endif // VECTOR2D_H
