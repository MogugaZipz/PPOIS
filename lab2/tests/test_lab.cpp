#include "catch.hpp"
#include "exceptions.h"
#include "lab/lab.h"
#include "treatment/treatment.h"

namespace
{
const LabTest glucose("GLU", "Глюкоза", 3.3, 5.5);
const LabTest hemoglobin("HGB", "Гемоглобин", 120.0, 160.0);
const Date today(10, 11, 2026);
}

TEST_CASE("LabTest")
{
    REQUIRE(glucose.is_within_norm(4.0));
    REQUIRE_FALSE(glucose.is_within_norm(6.1));
    REQUIRE_THROWS_AS(LabTest("GLU", "Глюкоза", 5.5, 3.3), InvalidDataException);
}

TEST_CASE("LabResult")
{
    REQUIRE(LabResult(glucose, 4.0, today).interpretation() == "норма");
    REQUIRE(LabResult(glucose, 2.0, today).interpretation() == "понижен");
    REQUIRE(LabResult(glucose, 7.0, today).interpretation() == "повышен");
    REQUIRE(LabResult(glucose, 7.0, today).is_abnormal());
}

TEST_CASE("LabOrder")
{
    REQUIRE_THROWS_AS(LabOrder(1, {}), InvalidDataException);
    LabOrder order(1, {glucose, hemoglobin});
    REQUIRE_THROWS_AS(order.add_result(LabResult(glucose, 7.0, today)), InvalidDataException);

    order.mark_sample_taken();
    REQUIRE_THROWS_AS(order.mark_sample_taken(), InvalidDataException);
    order.add_result(LabResult(glucose, 7.0, today));
    REQUIRE_THROWS_AS(order.add_result(LabResult(glucose, 4.0, today)), InvalidDataException);
    REQUIRE_FALSE(order.is_complete());

    order.add_result(LabResult(hemoglobin, 140.0, today));
    REQUIRE(order.is_complete());
    REQUIRE(order.abnormal_results().size() == 1);
}

TEST_CASE("Laboratory")
{
    Laboratory laboratory({glucose});
    laboratory.add_test(hemoglobin);
    REQUIRE(laboratory.find_test("HGB").get_code() == "HGB");
    REQUIRE_THROWS_AS(laboratory.find_test("XXX"), NotFoundException);

    Referral to_specialist(1, 10, ReferralType::SPECIALIST, "CARDIO", today);
    REQUIRE_THROWS_AS(laboratory.accept_order(to_specialist, {"GLU"}, today), InvalidDataException);

    Referral to_lab(2, 10, ReferralType::LAB, "LAB", today);
    REQUIRE_THROWS_AS(laboratory.accept_order(to_lab, {"XXX"}, today), NotFoundException);
    REQUIRE(to_lab.is_valid_on(today));

    LabOrder& order = laboratory.accept_order(to_lab, {"GLU"}, today);
    REQUIRE_FALSE(to_lab.is_valid_on(today));
    REQUIRE(laboratory.pending_orders().front() == &order);
    REQUIRE(&laboratory.find_order(1) == &order);
    REQUIRE_THROWS_AS(laboratory.find_order(2), NotFoundException);

    order.mark_sample_taken();
    order.add_result(LabResult(glucose, 4.0, today));
    REQUIRE(laboratory.pending_orders().empty());
}
