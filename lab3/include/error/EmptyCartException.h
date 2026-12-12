#pragma once

#include <string>

#include "error/DeliveryException.h"

namespace delivery
{
/**
 * @brief Операция над пустой корзиной: оформить заказ без блюд нельзя.
 */
class EmptyCartException : public DeliveryException
{
public:
    explicit EmptyCartException(const std::string& message);
};

}
