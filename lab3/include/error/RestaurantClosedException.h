#pragma once

#include <string>

#include "error/DeliveryException.h"

namespace delivery
{
/**
 * @brief Действие с рестораном, который закрыт или приостановлен.
 */
class RestaurantClosedException : public DeliveryException
{
public:
    explicit RestaurantClosedException(const std::string& message);
};

}
