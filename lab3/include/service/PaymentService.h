#pragma once

#include <map>
#include <memory>
#include <string>

#include "order/Order.h"
#include "payment/Invoice.h"
#include "payment/Payment.h"
#include "payment/Refund.h"

namespace delivery
{

/**
 * @brief Сервис оплаты: платежи, счета и возвраты.
 *
 * Авторизует оплату заказа с проверкой лимита, печатает счёт
 * и оформляет возврат за отменённый заказ.
 */
class PaymentService
{
public:
    /** @brief Сервис без платежей. */
    PaymentService();

    /**
     * @brief Оформляет и авторизует платёж за заказ.
     * @param order Заказ.
     * @param method Способ оплаты.
     * @param limitKopecks Доступный лимит в копейках.
     * @return Авторизованный платёж.
     * @throws PaymentDeclinedException Если сумма выше лимита.
     */
    std::shared_ptr<Payment> payFor(const std::shared_ptr<Order>& order, PaymentMethod method,
                                    long long limitKopecks);

    /**
     * @brief Платёж заказа.
     * @param orderNumber Номер заказа.
     * @throws OrderNotFoundException Если платежа нет.
     */
    std::shared_ptr<Payment> paymentFor(const std::string& orderNumber) const;

    /**
     * @brief Счёт за заказ.
     * @param order Заказ.
     */
    Invoice invoiceFor(const Order& order) const;

    /**
     * @brief Оформляет возврат за отменённый заказ.
     * @param order Отменённый заказ.
     * @param reason Причина возврата.
     * @throws InvalidDataException Если заказ не отменён или не оплачен.
     * @throws PaymentDeclinedException Если платёж не авторизован.
     */
    Refund refundFor(const std::shared_ptr<Order>& order, const std::string& reason);

    /** @return Число платежей. */
    int paymentCount() const;

private:
    std::map<std::string, std::shared_ptr<Payment>> payments_;
};

}
