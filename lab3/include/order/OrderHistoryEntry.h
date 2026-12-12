#pragma once

#include <string>

#include "order/OrderStatus.h"

namespace delivery
{

/**
 * @brief Запись журнала переходов статуса заказа.
 *
 * Неизменяемая строка истории: из какого статуса, в какой
 * и в какую минуту суток.
 */
class OrderHistoryEntry
{
public:
    /**
     * @brief Создаёт запись журнала.
     * @param from Предыдущий статус.
     * @param to Новый статус.
     * @param atMinute Минута суток перехода.
     */
    OrderHistoryEntry(OrderStatus from, OrderStatus to, int atMinute);

    /** @return Предыдущий статус. */
    OrderStatus from() const;

    /** @return Новый статус. */
    OrderStatus to() const;

    /** @return Минута суток перехода. */
    int atMinute() const;

    bool operator==(const OrderHistoryEntry& other) const;
    bool operator!=(const OrderHistoryEntry& other) const;

private:
    OrderStatus from_;
    OrderStatus to_;
    int atMinute_;
};

}
