#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "delivery/CourierAssignment.h"
#include "delivery/DeliveryRoute.h"
#include "delivery/DeliveryTracking.h"
#include "order/Order.h"
#include "registry/CourierRegistry.h"
#include "value/Money.h"

namespace delivery
{

/**
 * @brief Сервис доставки: курьеры, маршруты и трекинг.
 *
 * Назначает свободного курьера готовому заказу, ведёт маршрут
 * и журнал отслеживания, завершает доставку с выплатой курьеру.
 */
class DeliveryService
{
public:
    /**
     * @brief Создаёт сервис.
     * @param couriers Реестр курьеров.
     * @param payoutPercent Процент выплаты курьеру.
     * @param minimumPayout Минимальная выплата.
     */
    DeliveryService(CourierRegistry& couriers, int payoutPercent, Money minimumPayout);

    /**
     * @brief Назначает курьера готовому заказу.
     * @param order Заказ в статусе Ready.
     * @param atMinute Минута суток.
     * @throws OrderStatusConflictException Если заказ не готов.
     * @throws NoAvailableCourierException Если свободных курьеров нет.
     */
    void assignCourier(const std::shared_ptr<Order>& order, int atMinute);

    /**
     * @brief Курьер забирает заказ.
     * @param order Заказ в статусе Assigned.
     * @param atMinute Минута суток.
     */
    void pickup(const std::shared_ptr<Order>& order, int atMinute);

    /**
     * @brief Завершает доставку заказа.
     *
     * Переводит заказ в Delivered, платит курьеру и отмечает
     * завершение у клиента.
     * @param order Заказ в статусе PickedUp.
     * @param atMinute Минута суток.
     */
    void deliver(const std::shared_ptr<Order>& order, int atMinute);

    /**
     * @brief Маршрут доставки заказа.
     * @param order Заказ.
     * @throws OrderNotFoundException Если маршрут не строился.
     */
    const DeliveryRoute& routeFor(const Order& order) const;

    /**
     * @brief Журнал отслеживания заказа.
     * @param order Заказ.
     * @throws OrderNotFoundException Если отслеживания нет.
     */
    const DeliveryTracking& trackingFor(const Order& order) const;

    /**
     * @brief Назначение курьера заказу.
     * @param orderNumber Номер заказа.
     * @throws OrderNotFoundException Если назначения нет.
     */
    const CourierAssignment& assignmentFor(const std::string& orderNumber) const;

    /** @return Число активных назначений. */
    int activeAssignments() const;

    /** @return Число завершённых доставок. */
    int completedDeliveries() const;

private:
    CourierRegistry& couriers_;
    int payoutPercent_;
    Money minimumPayout_;
    std::map<std::string, CourierAssignment> assignments_;
    std::map<std::string, DeliveryRoute> routes_;
    std::map<std::string, DeliveryTracking> tracking_;
    int completedCount_;
};

}
