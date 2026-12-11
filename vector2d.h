#ifndef VECTOR2D_H
#define VECTOR2D_H

#include <iostream>

// Хранит координаты x и y и поддерживает операции над векторами.
class Vector2D {
public:
    // Сохраняет координаты двумерного вектора.
    Vector2D(double x = 0.0, double y = 0.0);
    // Возвращает координату x.
    double x() const;
    // Возвращает координату y.
    double y() const;
    // Вычисляет длину по формуле √(x² + y²).
    double length() const;

    // Возвращает вектор, умноженный на общий коэффициент.
    Vector2D scale(double factor) const;
    // Возвращает вектор с отдельным множителем для каждой координаты.
    Vector2D scale(double fx, double fy) const;
    // Умножает обе координаты текущего вектора на коэффициент.
    void scale(double factor);

    // Сравнивает длины векторов оператором ==.
    bool operator==(const Vector2D& other) const;
    // Сравнивает длины векторов оператором !=.
    bool operator!=(const Vector2D& other) const;
    // Сравнивает длины векторов оператором <.
    bool operator<(const Vector2D& other) const;
    // Сравнивает длины векторов оператором >.
    bool operator>(const Vector2D& other) const;
    // Сравнивает длины векторов оператором <=.
    bool operator<=(const Vector2D& other) const;
    // Сравнивает длины векторов оператором >=.
    bool operator>=(const Vector2D& other) const;

    // Возвращает сумму соответствующих координат.
    Vector2D operator+(const Vector2D& other) const;
    // Возвращает разность соответствующих координат.
    Vector2D operator-(const Vector2D& other) const;
    // Возвращает координаты, умноженные на число.
    Vector2D operator*(double factor) const;
    // Делит координаты на число. При нуле выбрасывает исключение.
    Vector2D operator/(double factor) const;
    // Прибавляет соответствующие координаты к текущему вектору.
    Vector2D& operator+=(const Vector2D& other);
    // Вычитает соответствующие координаты из текущего вектора.
    Vector2D& operator-=(const Vector2D& other);
    // Возвращает вектор с противоположными знаками координат.
    Vector2D operator-() const;

    // Возвращает координаты, умноженные на число.
    friend Vector2D operator*(double factor, const Vector2D& v);

private:
    double x_;
    double y_;
};

#endif // VECTOR2D_H
