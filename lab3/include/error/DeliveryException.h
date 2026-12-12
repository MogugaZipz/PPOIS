#pragma once

#include <stdexcept>
#include <string>

namespace delivery
{

/**
 * @brief Базовое исключение домена доставки еды.
 *
 * От него наследуются все специализированные исключения: некорректные
 * данные, отсутствующие блюда и рестораны, конфликты статусов заказа,
 * отказы оплаты и проблемы с курьерами.
 */
class DeliveryException : public std::runtime_error
{
public:
    /**
     * @brief Создаёт исключение.
     * @param message Текст сообщения об ошибке.
     */
    explicit DeliveryException(const std::string& message);
};

}
