#include "circle.h"

#include <cmath>
#include <iostream>

namespace {
constexpr double kPi = 3.14159265358979323846;
}

Circle::Circle(double radius)
    : radius_(radius)
{
}
// Сообщение позволяет увидеть момент уничтожения объекта. В main круг
// из new уничтожается при delete, а локальный c — при выходе из main.
Circle::~Circle() {
    std::cout << "Circle destroyed" << std::endl;
}
double Circle::area() const {
    return kPi * radius_ * radius_;
}
double Circle::perimeter() const {
    return 2.0 * kPi * radius_;
}
std::string Circle::name() const {
    return "Circle";
}
