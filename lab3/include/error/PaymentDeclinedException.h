#pragma once

#include <string>

#include "error/DeliveryException.h"

namespace delivery
{
/**
 * @brief Отказ оплаты: превышен лимит или недоступен метод.
 */
class PaymentDeclinedException : public DeliveryException
{
public:
    explicit PaymentDeclinedException(const std::string& message);
};

}
