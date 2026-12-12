#pragma once

#include <string>

#include "value/Money.h"

namespace delivery
{

/** @brief Способ оплаты заказа. */
enum class PaymentMethod
{
    CardOnline,
    CardOnDelivery,
    CashOnDelivery,
    CorporateAccount
};

/** @brief Состояние платежа. */
enum class PaymentStatus
{
    Pending,
    Authorized,
    Declined,
    Refunded
};

/**
 * @brief Платёж за заказ.
 *
 * Сумма, способ и состояние. Авторизация переводит ожидание
 * в авторизацию или отказ по лимиту.
 */
class Payment
{
public:
    /**
     * @brief Создаёт ожидаемый платёж.
     * @param orderNumber Номер заказа.
     * @param amount Сумма к оплате.
     * @param method Способ оплаты.
     * @throws InvalidDataException Если номер пуст или сумма нулевая.
     */
    Payment(std::string orderNumber, Money amount, PaymentMethod method);

    /** @return Номер оплаченного заказа. */
    const std::string& orderNumber() const;

    /** @return Сумма платежа. */
    const Money& amount() const;

    /** @return Способ оплаты. */
    PaymentMethod method() const;

    /** @return Состояние платежа. */
    PaymentStatus status() const;

    /**
     * @brief Авторизует платёж.
     * @param limitKopecks Лимит доступных средств в копейках.
     * @throws PaymentDeclinedException Если сумма выше лимита.
     */
    void authorize(long long limitKopecks);

    /**
     * @brief Отмечает платёж возвращённым.
     * @throws PaymentDeclinedException Если платёж не был авторизован.
     */
    void markRefunded();

    bool operator==(const Payment& other) const;
    bool operator!=(const Payment& other) const;

private:
    std::string orderNumber_;
    Money amount_;
    PaymentMethod method_;
    PaymentStatus status_;
};

}
