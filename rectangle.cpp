#include "rectangle.h"

// Сохраняет ширину и высоту прямоугольника.
Rectangle::Rectangle(double width, double height)
    : width_(width)
    , height_(height)
{
}
// Вычисляет площадь как произведение ширины и высоты.
double Rectangle::area() const {
    return width_ * height_;
}
// Удваивает сумму ширины и высоты.
double Rectangle::perimeter() const {
    return 2.0 * (width_ + height_);
}
// Возвращает название типа фигуры.
std::string Rectangle::name() const {
    return "Rectangle";
}
