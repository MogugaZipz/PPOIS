#include <algorithm>
#include <vector>
#include <istream>
#include <ostream>
using namespace std;

class Vect
{
    public:
    int x, y;

    Vect()
    {
        x = 0;
        y = 0;
    }

    Vect(int vect_x, int vect_y)
    {
        x = vect_x;
        y = vect_y;
    }

    bool operator==(const Vect& other) const
    {
    return x == other.x && y == other.y;
    }

    bool operator!=(const Vect& other) const
    {
        return x != other.x || y != other.y;
    }

    friend istream& operator>>(istream& in, Vect& vect)
    {
        in >> vect.x >> vect.y;

    }
};

class Rectangle
{
    private:

    Vect vect_lt, vect_rt, vect_lb, vect_rb;

    public:

    void set_vects(Vect vect1, Vect vect2)
    {
        int min_x = min(vect1.x, vect2.x);
        int max_x = max(vect1.x, vect2.x);
        int min_y = min(vect1.y, vect2.y);
        int max_y = max(vect1.y, vect2.y);

        vect_lb = Vect(min_x, min_y);
        vect_rt = Vect(max_x, max_y);
        vect_lt = Vect(min_x, max_y);
        vect_rb = Vect(max_x, min_y);
    }

    Rectangle(Vect vect1, Vect vect2)
    {
        set_vects(vect1, vect2);
    }

    vector<Vect> get_vects() const
    {
        return  {vect_lb, vect_lt, vect_rb, vect_rt};
    }

    void change_position(int dif_x, int dif_y)
    {
        vector<Vect*> vects = {&vect_lb, &vect_lt, &vect_rb, &vect_rt};
        for(int i = 0; i < vects.size(); i++)
        {
            vects[i]->x += dif_x;
            vects[i]->y += dif_y;
        }

    }

    void change_size(int dif_x = 0, int dif_y = 0)
    {
        if(dif_x >= 0 && dif_y >= 0)
        {
            vect_rt.x += dif_x;
            vect_rt.y += dif_y;
        }
        else
        {
            if(-dif_x > vect_rt.x - vect_lb.x)
            {
                vect_rt.x = vect_lt.x;
            }
            else
            {
                vect_rt.x = vect_rt.x + dif_x;
            }

            if(-dif_y > vect_rt.y - vect_lb.y)
            {
                vect_rt.y = vect_rb.y;
            }

            else
            {
                vect_rt.y = vect_rt.y + dif_y;
            }
        }

        vect_lt.y = vect_rt.y;
        vect_rb.x = vect_rt.x;

    }

    Rectangle& operator++()
    {
        vect_rt.x += 1;
        vect_rt.y += 1;

        vect_lt.y = vect_rt.y;
        vect_rb.x = vect_rt.x;
        return *this;
    }

    Rectangle operator++(int)
    {
        Rectangle temp = *this;
        ++(*this);
        return temp;
    }

    Rectangle& operator--()
    {
        if(vect_rt.x > vect_lb.x)
        {
            vect_rt.x -= 1;
            vect_rb.x = vect_rt.x;
        }
        if(vect_rt.y > vect_lb.y)
        {
            vect_rt.y -= 1;
            vect_lt.y = vect_rt.y;
        }
        return *this;
    }

    Rectangle operator--(int)
    {
        Rectangle temp = *this;
        --(*this);
        return temp;
    }

    Rectangle& operator+=(const Rectangle& other)
    {
        int min_x = min(this->vect_lb.x, other.vect_lb.x);
        int min_y = min(this->vect_lb.y, other.vect_lb.y);
        int max_x = max(this->vect_rt.x, other.vect_rt.x);
        int max_y = max(this->vect_rt.y, other.vect_rt.y);

        this->vect_lb = Vect(min_x, min_y);
        this->vect_lt = Vect(min_x, max_y);
        this->vect_rb = Vect(max_x, min_y);
        this->vect_rt = Vect(max_x, max_y);

        return *this;
    }

    Rectangle operator+(const Rectangle& other)
    {
        Rectangle union_rect = *this;
        union_rect += other;
        return union_rect;
    }


    Rectangle& operator-=(const Rectangle& other)
    {
        int min_x = max(this->vect_lb.x, other.vect_lb.x);
        int min_y = max(this->vect_lb.y, other.vect_lb.y);
        int max_x = min(this->vect_rt.x, other.vect_rt.x);
        int max_y = min(this->vect_rt.y, other.vect_rt.y);

        if(min_x > max_x || min_y > max_y)
        {
            this->vect_lb = Vect(0, 0);
            this->vect_lt = Vect(0, 0);
            this->vect_rb = Vect(0, 0);
            this->vect_rt = Vect(0, 0);
        }
        else
        {
            this->vect_lb = Vect(min_x, min_y);
            this->vect_lt = Vect(min_x, max_y);
            this->vect_rb = Vect(max_x, min_y);
            this->vect_rt = Vect(max_x, max_y);
        }

        return *this;
    }

    Rectangle operator-(const Rectangle& other)
    {
        Rectangle intersection_rect = *this;
        intersection_rect -= other;
        return intersection_rect; 
    }

    bool operator==(const Rectangle& other)
    {
        return get_vects() == other.get_vects();
    }

    bool operator!=(const Rectangle& other)
    {
        return get_vects() != other.get_vects();
    }

    friend ostream& operator<<(ostream& out, Rectangle& rectangle)
    {
        out << "Left bottom vect (" << rectangle.vect_lb.x << ", " << rectangle.vect_lb.y << ")\n"
            << "Left top vect (" << rectangle.vect_lt.x << ", " << rectangle.vect_lt.y << ")\n"
            << "Right bottom vect (" << rectangle.vect_rb.x << ", " << rectangle.vect_rb.y << ")\n"
            << "Right top vect (" << rectangle.vect_rt.x << ", " << rectangle.vect_rt.y << ")\n";
        return out;
    }

};