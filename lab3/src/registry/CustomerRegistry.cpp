#include "registry/CustomerRegistry.h"

#include "error/DuplicateCustomerException.h"
#include "error/InvalidDataException.h"
#include <algorithm>

namespace delivery
{

void CustomerRegistry::registerCustomer(std::shared_ptr<Customer> customer)
{
    if (customer == nullptr)
    {
        throw InvalidDataException("Клиент не задан");
    }
    if (containsPhone(customer->contact().phone()))
    {
        throw DuplicateCustomerException("Телефон уже зарегистрирован");
    }
    customers_.push_back(std::move(customer));
}

std::shared_ptr<Customer> CustomerRegistry::findByPhone(const std::string& phone) const
{
    const auto position = std::find_if(customers_.begin(), customers_.end(),
        [&phone](const std::shared_ptr<Customer>& customer) {
            return customer->contact().phone() == phone;
        });
    if (position == customers_.end())
    {
        return nullptr;
    }
    return *position;
}

bool CustomerRegistry::containsPhone(const std::string& phone) const
{
    return findByPhone(phone) != nullptr;
}

const std::vector<std::shared_ptr<Customer>>& CustomerRegistry::customers() const
{
    return customers_;
}

std::size_t CustomerRegistry::size() const
{
    return customers_.size();
}

void CustomerRegistry::clear()
{
    customers_.clear();
}

}
