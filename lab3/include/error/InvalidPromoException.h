#pragma once

#include <string>

#include "error/DeliveryException.h"

namespace delivery
{
/**
 * @brief Промокод не существует, истёк или условия не выполнены.
 */
class InvalidPromoException : public DeliveryException
{
public:
    explicit InvalidPromoException(const std::string& message);
};

}
