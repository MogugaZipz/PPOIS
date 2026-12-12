#pragma once

#include <string>

#include "error/DeliveryException.h"

namespace delivery
{
/**
 * @brief В зоне доставки нет свободного курьера.
 */
class NoAvailableCourierException : public DeliveryException
{
public:
    explicit NoAvailableCourierException(const std::string& message);
};

}
