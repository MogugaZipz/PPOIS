#pragma once

#include <map>
#include <string>

#include "order/Order.h"
#include "order/OrderStatus.h"
#include "value/Money.h"

namespace delivery
{

/**
 * @brief Отчёты по заказам сервиса доставки.
 *
 * Считает выручку, средний чек, статусы и популярность ресторанов.
 */
class ReportService
{
public:
    /**
     * @brief Создаёт отчётный сервис.
     * @param orders Сервис заказов.
     */
    explicit ReportService(const std::vector<std::shared_ptr<Order>>& orders);

    /** @return Число всех заказов. */
    int orderCount() const;

    /** @return Число доставленных заказов. */
    int deliveredCount() const;

    /** @return Число отменённых заказов. */
    int cancelledCount() const;

    /** @return Выручка по доставленным заказам. */
    Money revenue() const;

    /**
     * @brief Средний чек доставленных заказов.
     * @throws InvalidDataException Если доставленных заказов нет.
     */
    Money averageOrderTotal() const;

    /**
     * @brief Число заказов в каждом статусе.
     */
    std::map<OrderStatus, int> ordersByStatus() const;

    /**
     * @brief Число заказов каждого ресторана.
     */
    std::map<std::string, int> ordersByRestaurant() const;

    /**
     * @brief Самый популярный ресторан по числу заказов.
     * @throws InvalidDataException Если заказов нет.
     */
    std::string topRestaurant() const;

private:
    const std::vector<std::shared_ptr<Order>>& orders_;
};

}
