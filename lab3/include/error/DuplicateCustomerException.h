#pragma once

#include <string>

#include "error/DeliveryException.h"

namespace delivery
{
/**
 * @brief Регистрация клиента с уже занятым номером телефона.
 */
class DuplicateCustomerException : public DeliveryException
{
public:
    explicit DuplicateCustomerException(const std::string& message);
};

}
