#include "catch.hpp"
#include "exceptions.h"
#include "staff/staff.h"

TEST_CASE("Specialization")
{
    Specialization therapy("THER", "Терапевт", 20, false);
    REQUIRE(therapy.get_slot_minutes() == 20);
    REQUIRE(therapy.slots_in(TimeInterval(480, 550)) == 3);
    REQUIRE_THROWS_AS(Specialization("THER", "Терапевт", 0, false), InvalidDataException);
}
