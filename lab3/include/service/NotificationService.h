#pragma once

#include <string>
#include <vector>

#include "order/Order.h"
#include "order/OrderStatus.h"
#include "service/Notification.h"

namespace delivery
{

/**
 * @brief Сервис уведомлений о статусах заказа.
 *
 * По смене статуса формирует текст уведомления клиенту и хранит
 * журнал отправленных уведомлений.
 */
class NotificationService
{
public:
    /** @brief Сервис без отправленных уведомлений. */
    NotificationService();

    /**
     * @brief Отправляет уведомление о статусе заказа.
     * @param order Заказ.
     * @param atMinute Минута суток.
     */
    void notifyStatus(const Order& order, int atMinute);

    /**
     * @brief Отправляет произвольное уведомление.
     * @param phone Телефон адресата.
     * @param message Текст.
     * @param atMinute Минута суток.
     * @throws InvalidDataException Если телефон или текст пусты.
     */
    void notify(const std::string& phone, const std::string& message, int atMinute);

    /** @return Все отправленные уведомления. */
    const std::vector<Notification>& sent() const;

    /**
     * @brief Уведомления одного адресата.
     * @param phone Телефон адресата.
     */
    std::vector<Notification> forRecipient(const std::string& phone) const;

    /** @return Число отправленных уведомлений. */
    std::size_t sentCount() const;

private:
    static std::string messageForStatus(const Order& order);

    std::vector<Notification> sent_;
};

}
