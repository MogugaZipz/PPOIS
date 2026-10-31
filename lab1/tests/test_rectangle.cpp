#include <sstream>
#include "catch.hpp"
#include "Rectangle/rectangle.h"

TEST_CASE("Vect: construction, comparison and stream")
{
    Vect zero;
    REQUIRE(zero.x == 0);
    REQUIRE(zero.y == 0);

    Vect first(1, 2);
    REQUIRE(first == Vect(1, 2));
    REQUIRE(first != Vect(2, 1));

    std::istringstream input("3 4");
    input >> first;
    REQUIRE(first == Vect(3, 4));

    std::ostringstream output;
    output << first;
    REQUIRE(output.str() == "(3, 4)");
}

TEST_CASE("Rectangle: vertices are normalized")
{
    Rectangle rectangle(Vect(5, 6), Vect(1, 2));
    std::vector<Vect> vects = rectangle.get_vects();

    REQUIRE(vects[0] == Vect(1, 2));
    REQUIRE(vects[1] == Vect(1, 6));
    REQUIRE(vects[2] == Vect(5, 2));
    REQUIRE(vects[3] == Vect(5, 6));
}

TEST_CASE("Rectangle: move and resize")
{
    Rectangle rectangle(Vect(0, 0), Vect(2, 3));

    rectangle.change_position(1, -1);
    REQUIRE(rectangle == Rectangle(Vect(1, -1), Vect(3, 2)));

    rectangle.change_size(2, 1);
    REQUIRE(rectangle == Rectangle(Vect(1, -1), Vect(5, 3)));

    rectangle.change_size(-100, -100);
    REQUIRE(rectangle == Rectangle(Vect(1, -1), Vect(1, -1)));

    rectangle.change_size();
    REQUIRE(rectangle == Rectangle(Vect(1, -1), Vect(1, -1)));
}

TEST_CASE("Rectangle: increment and decrement")
{
    Rectangle rectangle(Vect(0, 0), Vect(2, 2));

    Rectangle old = rectangle++;
    REQUIRE(old == Rectangle(Vect(0, 0), Vect(2, 2)));
    REQUIRE(rectangle == Rectangle(Vect(0, 0), Vect(3, 3)));

    REQUIRE(++rectangle == Rectangle(Vect(0, 0), Vect(4, 4)));

    old = rectangle--;
    REQUIRE(old == Rectangle(Vect(0, 0), Vect(4, 4)));
    REQUIRE(rectangle == Rectangle(Vect(0, 0), Vect(3, 3)));

    REQUIRE(--rectangle == Rectangle(Vect(0, 0), Vect(2, 2)));
}

TEST_CASE("Rectangle: union")
{
    Rectangle first(Vect(0, 0), Vect(2, 2));
    Rectangle second(Vect(1, 1), Vect(4, 5));
    Rectangle expected(Vect(0, 0), Vect(4, 5));

    REQUIRE(first + second == expected);

    first += second;
    REQUIRE(first == expected);
}

TEST_CASE("Rectangle: intersection")
{
    Rectangle first(Vect(0, 0), Vect(3, 3));
    Rectangle second(Vect(1, 1), Vect(5, 5));
    Rectangle expected(Vect(1, 1), Vect(3, 3));

    REQUIRE(first - second == expected);

    first -= second;
    REQUIRE(first == expected);
}

TEST_CASE("Rectangle: empty intersection gives zero rectangle")
{
    Rectangle first(Vect(0, 0), Vect(1, 1));
    Rectangle second(Vect(5, 5), Vect(6, 6));

    REQUIRE(first - second == Rectangle());
}

TEST_CASE("Rectangle: comparison")
{
    Rectangle first(Vect(0, 0), Vect(1, 1));

    REQUIRE(first == Rectangle(Vect(1, 1), Vect(0, 0)));
    REQUIRE(first != Rectangle(Vect(0, 0), Vect(2, 2)));
}

TEST_CASE("Rectangle: input and output streams")
{
    Rectangle rectangle;
    std::istringstream input("4 3 0 1");
    input >> rectangle;
    REQUIRE(rectangle == Rectangle(Vect(0, 1), Vect(4, 3)));

    std::istringstream broken("1 2");
    Rectangle unchanged(Vect(7, 7), Vect(8, 8));
    broken >> unchanged;
    REQUIRE(unchanged == Rectangle(Vect(7, 7), Vect(8, 8)));

    std::ostringstream output;
    output << rectangle;
    REQUIRE(output.str() ==
        "Left bottom: (0, 1)\n"
        "Left top: (0, 3)\n"
        "Right bottom: (4, 1)\n"
        "Right top: (4, 3)\n");
}

TEST_CASE("Rectangle: copy is independent from the original")
{
    Rectangle original(Vect(0, 0), Vect(2, 2));
    Rectangle copy(original);
    REQUIRE(copy == original);

    copy.change_position(5, 5);
    REQUIRE(copy != original);

    Rectangle assigned;
    assigned = original;
    ++assigned;
    REQUIRE(original == Rectangle(Vect(0, 0), Vect(2, 2)));
    REQUIRE(assigned == Rectangle(Vect(0, 0), Vect(3, 3)));
}
