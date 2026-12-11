#include "vector2d.h"

#include <cmath>
#include <stdexcept>

// Сохраняет координаты двумерного вектора.
Vector2D::Vector2D(double x, double y)
    : x_(x)
    , y_(y)
{
}
// Возвращает координату x.
double Vector2D::x() const {
    return x_;
}
// Возвращает координату y.
double Vector2D::y() const {
    return y_;
}
// Вычисляет длину по формуле √(x² + y²).
double Vector2D::length() const {
    return std::sqrt(x_ * x_ + y_ * y_);
}

// Возвращает вектор, умноженный на общий коэффициент.
Vector2D Vector2D::scale(double factor) const {
    return Vector2D(x_ * factor, y_ * factor);
}
// Возвращает вектор с отдельным множителем для каждой координаты.
Vector2D Vector2D::scale(double fx, double fy) const {
    return Vector2D(x_ * fx, y_ * fy);
}
// Умножает обе координаты текущего вектора на коэффициент.
void Vector2D::scale(double factor) {
    x_ *= factor;
    y_ *= factor;
}

// Сравнивает длины векторов оператором ==.
bool Vector2D::operator==(const Vector2D& other) const {
    return length() == other.length();
}
// Сравнивает длины векторов оператором !=.
bool Vector2D::operator!=(const Vector2D& other) const {
    return !(*this == other);
}
// Сравнивает длины векторов оператором <.
bool Vector2D::operator<(const Vector2D& other) const {
    return length() < other.length();
}
// Сравнивает длины векторов оператором >.
bool Vector2D::operator>(const Vector2D& other) const {
    return other < *this;
}
// Сравнивает длины векторов оператором <=.
bool Vector2D::operator<=(const Vector2D& other) const {
    return !(other < *this);
}
// Сравнивает длины векторов оператором >=.
bool Vector2D::operator>=(const Vector2D& other) const {
    return !(*this < other);
}

// Возвращает сумму соответствующих координат.
Vector2D Vector2D::operator+(const Vector2D& other) const {
    return Vector2D(x_ + other.x_, y_ + other.y_);
}
// Возвращает разность соответствующих координат.
Vector2D Vector2D::operator-(const Vector2D& other) const {
    return Vector2D(x_ - other.x_, y_ - other.y_);
}
// Возвращает координаты, умноженные на число.
Vector2D Vector2D::operator*(double factor) const {
    return Vector2D(x_ * factor, y_ * factor);
}
// Делит координаты на число. При нуле выбрасывает исключение.
Vector2D Vector2D::operator/(double factor) const {
    if (factor == 0) {
        throw std::invalid_argument("Division by zero");
    }
    return Vector2D(x_ / factor, y_ / factor);
}
// Прибавляет соответствующие координаты к текущему вектору.
Vector2D& Vector2D::operator+=(const Vector2D& other) {
    x_ += other.x_;
    y_ += other.y_;
    return *this;
}
// Вычитает соответствующие координаты из текущего вектора.
Vector2D& Vector2D::operator-=(const Vector2D& other) {
    x_ -= other.x_;
    y_ -= other.y_;
    return *this;
}
// Возвращает вектор с противоположными знаками координат.
Vector2D Vector2D::operator-() const {
    return Vector2D(-x_, -y_);
}

// Возвращает описание вектора с его координатами.
std::string Vector2D::describe() const {
    return "2D vector (" + std::to_string(x_) + ", " + std::to_string(y_) + ")";
}

// Преобразует координаты двумерного вектора в строку.
std::string to_string(const Vector2D& v) {
    return "(" + std::to_string(v.x()) + ", " + std::to_string(v.y()) + ")";
}
// Выводит координаты вектора в переданный поток.
std::ostream& operator<<(std::ostream& os, const Vector2D& v) {
    os << to_string(v);
    return os;
}

// Возвращает координаты, умноженные на число.
Vector2D operator*(double factor, const Vector2D& v) {
    return Vector2D(factor * v.x_, factor * v.y_);
}
