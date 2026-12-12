#pragma once

#include <string>

#include "error/DeliveryException.h"

namespace delivery
{
/**
 * @brief Некорректные данные: пустые строки, отрицательные величины, неверные форматы.
 */
class InvalidDataException : public DeliveryException
{
public:
    explicit InvalidDataException(const std::string& message);
};

}
