#include <string>
#include "exceptions.h"
#include "lab/lab.h"
#include "treatment/treatment.h"

Laboratory::Laboratory(const std::vector<LabTest>& catalog): catalog(catalog)
{
}

void Laboratory::add_test(const LabTest& test)
{
    catalog.push_back(test);
}

LabOrder& Laboratory::accept_order(Referral& referral, const std::vector<std::string>& test_codes, const Date& date)
{
    if (referral.get_type() != ReferralType::LAB)
    {
        throw InvalidDataException("Направление не в лабораторию");
    }
    std::vector<LabTest> tests;
    tests.reserve(test_codes.size());
    for (const std::string& code : test_codes)
    {
        tests.push_back(find_test(code));
    }
    int order_id = static_cast<int>(orders.size()) + 1;
    LabOrder order(order_id, tests);
    referral.use(date);
    orders.push_back(order);
    return orders.back();
}

const LabTest& Laboratory::find_test(const std::string& code) const
{
    for (const LabTest& test : catalog)
    {
        if (test.get_code() == code)
        {
            return test;
        }
    }
    throw NotFoundException("Анализ не найден: " + code);
}

LabOrder& Laboratory::find_order(int order_id)
{
    for (LabOrder& order : orders)
    {
        if (order.get_order_id() == order_id)
        {
            return order;
        }
    }
    throw NotFoundException("Заказ не найден: " + std::to_string(order_id));
}

std::vector<LabOrder*> Laboratory::pending_orders()
{
    std::vector<LabOrder*> pending;
    for (LabOrder& order : orders)
    {
        if (!order.is_complete())
        {
            pending.push_back(&order);
        }
    }
    return pending;
}
