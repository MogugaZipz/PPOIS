#pragma once

#include <string>

#include "error/DeliveryException.h"

namespace delivery
{
/**
 * @brief Адрес доставки вне всех зон доставки ресторана.
 */
class OutOfDeliveryZoneException : public DeliveryException
{
public:
    explicit OutOfDeliveryZoneException(const std::string& message);
};

}
