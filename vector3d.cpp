#include "vector3d.h"

#include <cmath>

// Сохраняет x и y в базовом Vector2D и добавляет координату z.
Vector3D::Vector3D(double x, double y, double z)
    : Vector2D(x, y)
    , z_(z)
{
}
// Возвращает координату z.
double Vector3D::z() const {
    return z_;
}
// Вычисляет длину по формуле √(x² + y² + z²).
double Vector3D::length() const {
    return std::sqrt(x() * x() + y() * y() + z_ * z_);
}
// Возвращает описание вектора с его координатами.
std::string Vector3D::describe() const {
    return "3D vector (" + std::to_string(x()) + ", " + std::to_string(y())
        + ", " + std::to_string(z_) + ")";
}
