#include "billing/billing.h"
#include "catch.hpp"
#include "exceptions.h"
#include "patients/patients.h"

namespace
{
Person make_person()
{
    return Person("Анна", "Иванова", Date(1, 1, 1950), Address("Сурганова", "4"), ContactInfo("+375291234567"));
}

const MedicalService ultrasound("US", "УЗИ", 100.0);
const MedicalService massage("MASS", "Массаж", 50.0);
const DiscountPolicy policy({{BenefitCategory::PENSIONER, 30.0}, {BenefitCategory::VETERAN, 70.0}});
const Date today(10, 11, 2026);
}

TEST_CASE("MedicalService")
{
    REQUIRE(ultrasound.get_code() == "US");
    REQUIRE(ultrasound.get_price() == Approx(100.0));
}

TEST_CASE("PriceList")
{
    PriceList price_list({ultrasound});
    price_list.add_service(massage);
    REQUIRE(price_list.find("MASS").get_price() == Approx(50.0));
    REQUIRE_THROWS_AS(price_list.find("XXX"), NotFoundException);
}

TEST_CASE("DiscountPolicy")
{
    Patient pensioner(make_person(), 1, BenefitCategory::PENSIONER);
    Patient veteran(make_person(), 2, BenefitCategory::VETERAN);
    Patient regular(make_person(), 3);
    REQUIRE(policy.discount_for(pensioner) == Approx(30.0));
    REQUIRE(policy.discount_for(veteran) == Approx(config::MAX_DISCOUNT_PERCENT));
    REQUIRE(policy.discount_for(regular) == Approx(0.0));
    REQUIRE(policy.apply(100.0, pensioner) == Approx(70.0));

    DiscountPolicy changed = policy;
    changed.set_discount(BenefitCategory::NONE, 10.0);
    REQUIRE(changed.discount_for(regular) == Approx(10.0));
}

TEST_CASE("Invoice")
{
    Patient pensioner(make_person(), 1, BenefitCategory::PENSIONER,
                      InsurancePolicy("ДМС-1", "Белгосстрах", Date(31, 12, 2026), 60.0));
    Invoice invoice(1, &pensioner);
    invoice.add_service(ultrasound);
    invoice.add_service(massage);
    REQUIRE(invoice.total(policy, today) == Approx(45.0));
    REQUIRE(invoice.total(policy, Date(1, 1, 2027)) == Approx(105.0));

    invoice.close(policy, today);
    REQUIRE(pensioner.get_insurance().remaining_coverage() == Approx(0.0));
    REQUIRE(invoice.total(policy, today) == Approx(0.0));
    REQUIRE_THROWS_AS(invoice.add_service(massage), InvoiceAlreadyPaidException);
    REQUIRE_THROWS_AS(invoice.close(policy, today), InvoiceAlreadyPaidException);
}

TEST_CASE("Payment")
{
    Patient regular(make_person(), 1);
    Invoice invoice(7, &regular);
    invoice.add_service(ultrasound);
    REQUIRE_THROWS_AS(Payment::process(invoice, 90.0, PaymentMethod::CASH, policy, today), InvalidDataException);

    Payment payment = Payment::process(invoice, 120.0, PaymentMethod::CASH, policy, today);
    REQUIRE(payment.change() == Approx(20.0));
    REQUIRE_THROWS_AS(Payment::process(invoice, 120.0, PaymentMethod::CARD, policy, today),
                      InvoiceAlreadyPaidException);
}
