#pragma once

#include <string>

#include "error/DeliveryException.h"

namespace delivery
{
/**
 * @brief В корзине есть блюдо с аллергеном клиента.
 */
class AllergenConflictException : public DeliveryException
{
public:
    explicit AllergenConflictException(const std::string& message);
};

}
