# Практика 7 — абстрактные классы: `Shape` и иерархия фигур, `Vector3D`

Ветка `practise-7`. Тема: абстрактные классы, чисто виртуальные функции,
виртуальные деструкторы, полиморфные коллекции.

## Файлы

| Файл | Что внутри |
|---|---|
| `shape.h` / `shape.cpp` | Абстрактный базовый класс `Shape` |
| `circle.h` / `circle.cpp` | `Circle` — круг |
| `rectangle.h` / `rectangle.cpp` | `Rectangle` — прямоугольник |
| `triangle.h` / `triangle.cpp` | `Triangle` — треугольник |
| `vector2d.h` / `vector2d.cpp` | `Vector2D` из практики 6 + виртуальные `length()`, `describe()`, `to_string`, `operator<<` |
| `vector3d.h` / `vector3d.cpp` | `Vector3D : public Vector2D` |
| `main.cpp` | Демонстрация полиморфизма |
| `tests/` | Тесты |

## Что происходит в коде

### Абстрактный класс `Shape`

```cpp
class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual double perimeter() const = 0;
    virtual std::string name() const = 0;
    virtual std::string describe() const;
};
```

- `= 0` делает методы **чисто виртуальными**: создать объект `Shape`
  нельзя, класс задаёт только интерфейс.
- **Виртуальный деструктор** — обязателен для полиморфной базы: при
  `delete` через `Shape*` корректно вызовется деструктор потомка.
- `describe()` — обычный виртуальный метод с реализацией: собирает строку
  из виртуальных `name()`, `area()`, `perimeter()`. Общий код написан один
  раз в базе, конкретика подставляется из потомка (идиома NVI в простом
  виде).
- `operator<<` для `Shape` позволяет печатать любую фигуру через `std::cout`.

### Конкретные фигуры

Каждый класс реализует все чисто виртуальные методы с `override`:

- `Circle` — πr² и 2πr; у него для демонстрации определён деструктор,
  печатающий `Circle destroyed` (видно, что он вызывается при `delete`
  через указатель на базу);
- `Rectangle` — w·h и 2(w+h);
- `Triangle` — периметр a+b+c, площадь по формуле Герона.

### `Vector2D` → `Vector3D`

В `Vector2D` методы `length()` и `describe()` стали `virtual`, добавлены
свободные `to_string()` и `operator<<`. `Vector3D` наследует `Vector2D`,
добавляет координату `z_` и переопределяет `length()` (теперь
√(x² + y² + z²)) и `describe()`.

### `main.cpp`

1. Печать векторов через `operator<<` и `to_string()`.
2. Полиморфизм через указатели: `Vector2D* ptr = &v3;` — `ptr->length()`
   возвращает **3D**-длину, потому что метод виртуальный.
3. Массив `Vector2D*` из 2D- и 3D-векторов — у каждого вызывается своя
   версия `describe()`.
4. Массив `Shape*` из круга, прямоугольника и треугольника — цикл печатает
   каждую фигуру через `operator<<`, не зная её конкретного типа.
5. `new Circle(5.0)` → `delete` через `Shape*`: благодаря виртуальному
   деструктору печатается `Circle destroyed`.

## Сборка и запуск

```bash
g++ -std=c++17 -Wall -Wextra -pedantic \
    shape.cpp circle.cpp rectangle.cpp triangle.cpp \
    vector2d.cpp vector3d.cpp main.cpp -o practice
./practice
```
