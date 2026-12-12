#pragma once

#include <string>

#include "error/DeliveryException.h"

namespace delivery
{
/**
 * @brief Обращение к заказу, которого нет в системе.
 */
class OrderNotFoundException : public DeliveryException
{
public:
    explicit OrderNotFoundException(const std::string& message);
};

}
