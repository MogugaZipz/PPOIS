#include <iostream>
#include <string>
#include  <vector>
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

};

class Rectangle
{
    public:
    Vect vect_lt, vect_rt, vect_lb, vect_rb;

    Rectangle(Vect vect1, Vect vect2)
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

    vector<Vect> get_vects()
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

    void change_size(int dif_x = 0; int dif_y = 0)
    {
        if(dif_x >= 0 && dif_y >= 0)
        {
            vect_rt.x += dif_x;
            vect_rt.y += dif_y;
        }
        else
        {
            if(-dif_x > vect_rt.x)
            {
                vect_rt.x = vect_lt.x;
            }
            else
            {
                vect_rt.x = vect_rt.x + dif_x;
            }

            if(-dif_y > vect_rt.y)
            {
                vect_rt.y = vect_rb.y;
            }
            else
            {
                vect_rt.y = vect_rt.y + dif_y;
            }
        }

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
        vect_rt.x -= 1;
        vect_rt.y -= 1;

        vect_lt.y = vect_rt.y;
        vect_rb.x = vect_rt.x;
        return *this;
    }

    Rectangle operator--()
    {
        Rectangle temp = *this;
        --(*this);
        return temp;
    }

    Rectangle& operator+=(const Rectangle& other)
    {
        min_x = min(this->vect_lb.x, other->vect_lb.x);
        min_y = min(this->vect_lb.y, other->vect_lb.y);
        max_x = max(this->vect_rt.x, other->vect_rt.x);
        max_y = max(this->vect_rt.y, other->vect_rt.y);

        this->vect_lb = Vect(min_x, min_y);
        this->vect_lt = Vect(min_x, max_y);
        this->vect_rb = Vect(max_x, min_y);
        this->vect_rt = Vect(max_x, max_y);

        return *this;
    }

    Rectangle operator+(const Rectangle& other)
    {
        union_rect = *this;
        union_rect += *other;
        return union_rect;
    }


    Rectangle& operator-=(const Rectangle& other)
    {
        min_x = max(this->vect_lb.x, other->vect_lb.x);
        min_y = max(this->vect_lb.y, other->vect_lb.y);
        max_x = min(this->vect_rt.x, other->vect_rt.x);
        max_y = min(this->vect_rt.y, other->vect_rt.y);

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
        intersection_rect = *this;
        intersection_rect -= other;
        return intersection_rect; 
    }

    private:




};