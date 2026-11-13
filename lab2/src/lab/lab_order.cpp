#include <algorithm>
#include "exceptions.h"
#include "lab/lab.h"

LabOrder::LabOrder(int order_id, const std::vector<LabTest>& tests):
    order_id(order_id), tests(tests), sample_taken(false)
{
    if (tests.empty())
    {
        throw InvalidDataException("В заказе нет анализов");
    }
}

void LabOrder::mark_sample_taken()
{
    if (sample_taken)
    {
        throw InvalidDataException("Биоматериал уже взят");
    }
    sample_taken = true;
}

void LabOrder::add_result(const LabResult& result)
{
    if (!sample_taken)
    {
        throw InvalidDataException("Биоматериал ещё не взят");
    }
    const std::string& code = result.get_test().get_code();
    bool in_order = std::any_of(tests.begin(), tests.end(),
                                [&code](const LabTest& test) { return test.get_code() == code; });
    bool already_added = std::any_of(results.begin(), results.end(),
                                     [&code](const LabResult& added) { return added.get_test().get_code() == code; });
    if (!in_order || already_added)
    {
        throw InvalidDataException("Анализа нет в заказе или результат уже внесён");
    }
    results.push_back(result);
}

bool LabOrder::is_complete() const
{
    return results.size() == tests.size();
}

std::vector<LabResult> LabOrder::abnormal_results() const
{
    std::vector<LabResult> abnormal;
    for (const LabResult& result : results)
    {
        if (result.is_abnormal())
        {
            abnormal.push_back(result);
        }
    }
    return abnormal;
}

int LabOrder::get_order_id() const
{
    return order_id;
}
