#include "catch.hpp"
#include "exceptions.h"
#include "pharmacy/pharmacy.h"

TEST_CASE("Vaccine")
{
    Vaccine vaccine("Гепатит B", 3, 30);
    REQUIRE(vaccine.get_name() == "Гепатит B");
    REQUIRE(vaccine.get_doses_required() == 3);
    REQUIRE(vaccine.is_interval_satisfied(Date(1, 10, 2026), Date(31, 10, 2026)));
    REQUIRE_FALSE(vaccine.is_interval_satisfied(Date(1, 10, 2026), Date(30, 10, 2026)));
}

TEST_CASE("VaccinationRecord")
{
    Vaccine vaccine("Гепатит B", 3, 30);
    VaccinationRecord first_dose(vaccine, Date(1, 10, 2026), 1);
    REQUIRE(first_dose.get_vaccine().get_name() == "Гепатит B");
    REQUIRE(first_dose.get_date() == Date(1, 10, 2026));
    REQUIRE(first_dose.get_dose_number() == 1);
    REQUIRE_FALSE(first_dose.completes_course());
    REQUIRE(VaccinationRecord(vaccine, Date(1, 12, 2026), 3).completes_course());
}

TEST_CASE("StockItem")
{
    StockItem syringes("Шприц 5 мл", 10, 5);
    REQUIRE(syringes.get_name() == "Шприц 5 мл");
    REQUIRE_FALSE(syringes.needs_restock());
    syringes.take(6);
    REQUIRE(syringes.needs_restock());
    REQUIRE_THROWS_AS(syringes.take(5), InsufficientStockException);
    syringes.add(10);
    REQUIRE_FALSE(syringes.needs_restock());
}

TEST_CASE("Inventory")
{
    Inventory inventory;
    inventory.add_item(StockItem("Гепатит B", 2, 3));
    inventory.add_item(StockItem("Шприц 5 мл", 10, 5));
    REQUIRE(inventory.low_stock().size() == 1);

    inventory.restock("Гепатит B", 5);
    REQUIRE(inventory.low_stock().empty());
    inventory.consume("Шприц 5 мл", 6);
    REQUIRE(inventory.low_stock().front().get_name() == "Шприц 5 мл");
    REQUIRE_THROWS_AS(inventory.consume("Бинт", 1), NotFoundException);
    REQUIRE_THROWS_AS(inventory.restock("Бинт", 1), NotFoundException);
}
