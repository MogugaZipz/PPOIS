#pragma once

#include <string>

#include "error/DeliveryException.h"

namespace delivery
{
/**
 * @brief Обращение к блюду, которого нет в меню.
 */
class DishNotFoundException : public DeliveryException
{
public:
    explicit DishNotFoundException(const std::string& message);
};

}
