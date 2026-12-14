#include "vector2d.h"

#include <cmath>
#include <stdexcept>

Vector2D::Vector2D(double x, double y)
    : x_(x)
    , y_(y)
{
}
double Vector2D::x() const {
    return x_;
}
double Vector2D::y() const {
    return y_;
}
double Vector2D::length() const {
    return std::sqrt(x_ * x_ + y_ * y_);
}

// Возвращаем отдельный объект. У исходного вектора координаты сохраняются.
Vector2D Vector2D::scale(double factor) const {
    return Vector2D(x_ * factor, y_ * factor);
}
Vector2D Vector2D::scale(double fx, double fy) const {
    return Vector2D(x_ * fx, y_ * fy);
}
// Неконстантная перегрузка меняет исходный объект и возвращает void.
// Именно она выбирается для s.scale(5.0), когда s не const.
void Vector2D::scale(double factor) {
    x_ *= factor;
    y_ *= factor;
}

// Сравниваем вычисленные double точным ==. Погрешность округления здесь
// не учитывается; математически равные длины не всегда дадут true.
bool Vector2D::operator==(const Vector2D& other) const {
    return length() == other.length();
}
bool Vector2D::operator!=(const Vector2D& other) const {
    return !(*this == other);
}
bool Vector2D::operator<(const Vector2D& other) const {
    return length() < other.length();
}
bool Vector2D::operator>(const Vector2D& other) const {
    return other < *this;
}
bool Vector2D::operator<=(const Vector2D& other) const {
    return !(other < *this);
}
bool Vector2D::operator>=(const Vector2D& other) const {
    return !(*this < other);
}

Vector2D Vector2D::operator+(const Vector2D& other) const {
    return Vector2D(x_ + other.x_, y_ + other.y_);
}
Vector2D Vector2D::operator-(const Vector2D& other) const {
    return Vector2D(x_ - other.x_, y_ - other.y_);
}
Vector2D Vector2D::operator*(double factor) const {
    return Vector2D(x_ * factor, y_ * factor);
}
// Проверяем ноль до деления обеих координат; исключение прервёт вызов
// до создания результата, исходный вектор не меняется.
Vector2D Vector2D::operator/(double factor) const {
    if (factor == 0) {
        throw std::invalid_argument("Division by zero");
    }
    return Vector2D(x_ / factor, y_ / factor);
}
// Возвращаем ссылку на изменённый левый операнд. *this — сам объект:
// это позволяет записать (a += b) += c без создания промежуточного вектора.
Vector2D& Vector2D::operator+=(const Vector2D& other) {
    x_ += other.x_;
    y_ += other.y_;
    return *this;
}
Vector2D& Vector2D::operator-=(const Vector2D& other) {
    x_ -= other.x_;
    y_ -= other.y_;
    return *this;
}
Vector2D Vector2D::operator-() const {
    return Vector2D(-x_, -y_);
}

std::string Vector2D::describe() const {
    return "2D vector (" + std::to_string(x_) + ", " + std::to_string(y_) + ")";
}

// Эта свободная функция берёт только x и y через геттеры. В отличие от
// describe(), сама она не виртуальна и не добавит координату z.
std::string to_string(const Vector2D& v) {
    return "(" + std::to_string(v.x()) + ", " + std::to_string(v.y()) + ")";
}
// Возвращаем тот же поток, чтобы работала цепочка cout << v << endl.
// Вывод здесь делегирован двумерной свободной функции to_string().
std::ostream& operator<<(std::ostream& os, const Vector2D& v) {
    os << to_string(v);
    return os;
}

Vector2D operator*(double factor, const Vector2D& v) {
    return Vector2D(factor * v.x_, factor * v.y_);
}
