#ifndef RECTANGLE_H
#define RECTANGLE_H

#include <iostream>
#include <vector>

/**
 * @brief Точка на плоскости с целочисленными координатами.
 *
 * Простая структура-значение (как std::pair): поля открыты, инвариантов нет.
 * Инкапсуляция нужна классу Rectangle, который хранит свои вершины закрыто.
 */
struct Vect
{
    int x; ///< Координата по оси X
    int y; ///< Координата по оси Y

    /// Создаёт точку (0, 0).
    Vect();

    /// Создаёт точку с заданными координатами.
    Vect(int vect_x, int vect_y);

    /// Точки равны, если равны обе координаты.
    bool operator==(const Vect& other) const;

    /// Точки не равны, если отличается хотя бы одна координата.
    bool operator!=(const Vect& other) const;

    /// Читает из потока две координаты: x и y.
    friend std::istream& operator>>(std::istream& in, Vect& vect);

    /// Выводит точку в виде (x, y).
    friend std::ostream& operator<<(std::ostream& out, const Vect& vect);
};

/**
 * @brief Прямоугольник со сторонами, параллельными осям координат.
 *
 * Вершины хранятся в целых числах. Размер прямоугольника не бывает
 * отрицательным: при уменьшении он сворачивается в точку или отрезок.
 */
class Rectangle
{
private:
    Vect vect_lt;
    Vect vect_rt;
    Vect vect_lb;
    Vect vect_rb;

public:
    /// Создаёт прямоугольник по двум противоположным вершинам.
    Rectangle(Vect vect1 = Vect(), Vect vect2 = Vect());

    /// Конструктор копирования: поля — значения, поэтому достаточно поэлементного копирования.
    Rectangle(const Rectangle& other) = default;

    /// Присваивание копированием; динамических ресурсов нет, деструктор по умолчанию.
    Rectangle& operator=(const Rectangle& other) = default;

    /// Задаёт прямоугольник по двум противоположным вершинам (в любом порядке).
    void set_vects(Vect vect1, Vect vect2);

    /// @return вершины в порядке: левая нижняя, левая верхняя, правая нижняя, правая верхняя.
    std::vector<Vect> get_vects() const;

    /// Сдвигает прямоугольник на (dif_x, dif_y).
    void change_position(int dif_x, int dif_y);

    /**
     * @brief Изменяет ширину и высоту; левая нижняя вершина остаётся на месте.
     * @param dif_x изменение ширины
     * @param dif_y изменение высоты
     */
    void change_size(int dif_x = 0, int dif_y = 0);

    /// Увеличивает размер на единицу по каждой оси (префиксная форма).
    Rectangle& operator++();
    /// Увеличивает размер на единицу по каждой оси; возвращает прежнее значение.
    Rectangle operator++(int);

    /// Уменьшает размер на единицу по каждой оси (префиксная форма).
    Rectangle& operator--();
    /// Уменьшает размер на единицу по каждой оси; возвращает прежнее значение.
    Rectangle operator--(int);

    /// Заменяет прямоугольник наименьшим, содержащим оба.
    Rectangle& operator+=(const Rectangle& other);
    /// @return наименьший прямоугольник, содержащий оба.
    Rectangle operator+(const Rectangle& other) const;

    /// Заменяет прямоугольник пересечением; при отсутствии пересечения получается точка (0, 0).
    Rectangle& operator-=(const Rectangle& other);
    /// @return пересечение прямоугольников.
    Rectangle operator-(const Rectangle& other) const;

    /// Прямоугольники равны, если равны все вершины.
    bool operator==(const Rectangle& other) const;
    /// Обратная операция к operator==.
    bool operator!=(const Rectangle& other) const;

    /// Читает из потока две противоположные вершины (четыре числа).
    friend std::istream& operator>>(std::istream& in, Rectangle& rectangle);

    /// Выводит четыре вершины в поток.
    friend std::ostream& operator<<(
        std::ostream& out,
        const Rectangle& rectangle
    );
};

#endif
