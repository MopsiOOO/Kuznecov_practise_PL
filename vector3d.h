#ifndef VECTOR3D_H
#define VECTOR3D_H

#include <string>
#include "vector2d.h"

// Расширяет двумерный вектор координатой z.
class Vector3D : public Vector2D {
public:
    // Сохраняет x и y в базовом Vector2D и добавляет координату z.
    Vector3D(double x = 0.0, double y = 0.0, double z = 0.0);
    // Возвращает координату z.
    double z() const;
    // Вычисляет длину по формуле √(x² + y² + z²).
    double length() const override;
    // Возвращает описание вектора с его координатами.
    std::string describe() const override;
private:
    double z_;
};

#endif // VECTOR3D_H
