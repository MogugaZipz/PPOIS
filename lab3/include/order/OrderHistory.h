#pragma once

#include <vector>

#include "order/OrderHistoryEntry.h"
#include "order/OrderStatus.h"

namespace delivery
{

/**
 * @brief Журнал переходов статуса одного заказа.
 *
 * Добавляет записи о смене статуса и отвечает на вопросы:
 * когда заказ был подтверждён, был ли отменён, сколько переходов.
 */
class OrderHistory
{
public:
    /** @brief Пустой журнал. */
    OrderHistory();

    /**
     * @brief Записывает переход статуса.
     * @param from Предыдущий статус.
     * @param to Новый статус.
     * @param atMinute Минута суток.
     */
    void record(OrderStatus from, OrderStatus to, int atMinute);

    /** @return Записи журнала в порядке добавления. */
    const std::vector<OrderHistoryEntry>& entries() const;

    /** @return Число записей. */
    std::size_t size() const;

    /**
     * @brief Ищет переход в заданный статус.
     * @param status Искомый статус.
     * @return Запись или nullptr, если перехода не было.
     */
    const OrderHistoryEntry* findTransitionTo(OrderStatus status) const;

    /**
     * @brief Проверяет, отменялся ли заказ.
     */
    bool wasCancelled() const;

    /**
     * @brief Последняя запись журнала.
     * @throws InvalidDataException Если журнал пуст.
     */
    const OrderHistoryEntry& lastEntry() const;

private:
    std::vector<OrderHistoryEntry> entries_;
};

}
