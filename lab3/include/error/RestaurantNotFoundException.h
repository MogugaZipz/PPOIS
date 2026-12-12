#pragma once

#include <string>

#include "error/DeliveryException.h"

namespace delivery
{
/**
 * @brief Обращение к ресторану, которого нет в реестре.
 */
class RestaurantNotFoundException : public DeliveryException
{
public:
    explicit RestaurantNotFoundException(const std::string& message);
};

}
