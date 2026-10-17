#include "rectangle.h"
#include <algorithm>

Vect::Vect(): x(0), y(0)
{
}

Vect::Vect(int vect_x, int vect_y): x(vect_x), y(vect_y)
{
}

bool Vect::operator==(const Vect& other) const
{
    return x == other.x && y == other.y;
}

bool Vect::operator!=(const Vect& other) const
{
    return !(*this == other);
}

std::istream& operator>>(std::istream& in, Vect& vect)
{
    in >> vect.x >> vect.y;
    return in;
}

Rectangle::Rectangle(Vect vect1, Vect vect2)
{
    set_vects(vect1, vect2);
}

void Rectangle::set_vects(Vect vect1, Vect vect2)
{
    int min_x = std::min(vect1.x, vect2.x);
    int max_x = std::max(vect1.x, vect2.x);
    int min_y = std::min(vect1.y, vect2.y);
    int max_y = std::max(vect1.y, vect2.y);

    vect_lb = Vect(min_x, min_y);
    vect_rt = Vect(max_x, max_y);
    vect_lt = Vect(min_x, max_y);
    vect_rb = Vect(max_x, min_y);
}

std::vector<Vect> Rectangle::get_vects() const
{
    return {vect_lb, vect_lt, vect_rb, vect_rt};
}

void Rectangle::change_position(int dif_x, int dif_y)
{
    vect_lb.x += dif_x;
    vect_lb.y += dif_y;

    vect_lt.x += dif_x;
    vect_lt.y += dif_y;

    vect_rb.x += dif_x;
    vect_rb.y += dif_y;

    vect_rt.x += dif_x;
    vect_rt.y += dif_y;
}

void Rectangle::change_size(int dif_x, int dif_y)
{
    int new_width = std::max(0, vect_rt.x - vect_lb.x + dif_x);
    int new_height = std::max(0, vect_rt.y - vect_lb.y + dif_y);

    set_vects(vect_lb, Vect(vect_lb.x + new_width, vect_lb.y + new_height));
}

Rectangle& Rectangle::operator++()
{
    change_size(1, 1);
    return *this;
}

Rectangle Rectangle::operator++(int)
{
    Rectangle old = *this;
    ++(*this);
    return old;
}

Rectangle& Rectangle::operator--()
{
    change_size(-1, -1);
    return *this;
}

Rectangle Rectangle::operator--(int)
{
    Rectangle old = *this;
    --(*this);
    return old;
}

Rectangle& Rectangle::operator+=(const Rectangle& other)
{
    int min_x = std::min(vect_lb.x, other.vect_lb.x);
    int min_y = std::min(vect_lb.y, other.vect_lb.y);
    int max_x = std::max(vect_rt.x, other.vect_rt.x);
    int max_y = std::max(vect_rt.y, other.vect_rt.y);

    set_vects(Vect(min_x, min_y), Vect(max_x, max_y));
    return *this;
}

Rectangle Rectangle::operator+(const Rectangle& other) const
{
    Rectangle result = *this;
    result += other;
    return result;
}

Rectangle& Rectangle::operator-=(const Rectangle& other)
{
    int min_x = std::max(vect_lb.x, other.vect_lb.x);
    int min_y = std::max(vect_lb.y, other.vect_lb.y);
    int max_x = std::min(vect_rt.x, other.vect_rt.x);
    int max_y = std::min(vect_rt.y, other.vect_rt.y);

    if(min_x > max_x || min_y > max_y)
    {
        set_vects(Vect(0, 0), Vect(0, 0));
    }
    else
    {
        set_vects(Vect(min_x, min_y), Vect(max_x, max_y));
    }
    return *this;
}

Rectangle Rectangle::operator-(const Rectangle& other) const
{
    Rectangle result = *this;
    result -= other;
    return result;
}

bool Rectangle::operator==(const Rectangle& other) const
{
    return get_vects() == other.get_vects();
}

bool Rectangle::operator!=(const Rectangle& other) const
{
    return !(*this == other);
}

std::istream& operator>>(std::istream& in, Rectangle& rectangle)
{
    Vect vect1;
    Vect vect2;
    if(in >> vect1 >> vect2)
    {
        rectangle.set_vects(vect1, vect2);
    }
    return in;
}

std::ostream& operator<<(std::ostream& out, const Rectangle& rectangle)
{
    out << "Left bottom: (" << rectangle.vect_lb.x << ", " << rectangle.vect_lb.y << ")\n"
        << "Left top: (" << rectangle.vect_lt.x << ", " << rectangle.vect_lt.y << ")\n"
        << "Right bottom: (" << rectangle.vect_rb.x << ", " << rectangle.vect_rb.y << ")\n"
        << "Right top: (" << rectangle.vect_rt.x << ", " << rectangle.vect_rt.y << ")\n";
    return out;
}
