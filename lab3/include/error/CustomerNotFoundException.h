#pragma once

#include <string>

#include "error/DeliveryException.h"

namespace delivery
{

/**
 * @brief Обращение к клиенту, которого нет в реестре.
 */
class CustomerNotFoundException : public DeliveryException
{
public:
    explicit CustomerNotFoundException(const std::string& message);
};

}
