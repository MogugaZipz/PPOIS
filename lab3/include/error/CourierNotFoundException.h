#pragma once

#include <string>

#include "error/DeliveryException.h"

namespace delivery
{
/**
 * @brief Обращение к курьеру, которого нет в реестре.
 */
class CourierNotFoundException : public DeliveryException
{
public:
    explicit CourierNotFoundException(const std::string& message);
};

}
