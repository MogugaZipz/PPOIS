#pragma once

#include <string>

#include "error/DeliveryException.h"

namespace delivery
{
/**
 * @brief Недопустимый переход статуса заказа.
 */
class OrderStatusConflictException : public DeliveryException
{
public:
    explicit OrderStatusConflictException(const std::string& message);
};

}
