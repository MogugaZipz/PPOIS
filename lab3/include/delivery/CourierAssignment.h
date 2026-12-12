#pragma once

#include <memory>
#include <string>

#include "people/Courier.h"
#include "value/Money.h"

namespace delivery
{

/**
 * @brief Назначение курьера на заказ.
 *
 * Связка «курьер — заказ» с расчётом выплаты курьеру: процент
 * от суммы заказа, но не меньше минимума.
 */
class CourierAssignment
{
public:
    /**
     * @brief Создаёт назначение.
     * @param orderNumber Номер заказа.
     * @param courier Курьер.
     * @param payoutPercent Процент выплаты от суммы заказа, 1..50.
     * @param minimumPayout Минимальная выплата.
     * @throws InvalidDataException Если номер пуст или процент вне диапазона.
     */
    CourierAssignment(std::string orderNumber, std::shared_ptr<Courier> courier,
                      int payoutPercent, Money minimumPayout);

    /** @return Номер заказа. */
    const std::string& orderNumber() const;

    /** @return Курьер назначения. */
    const std::shared_ptr<Courier>& courierPtr() const;

    /** @return Процент выплаты. */
    int payoutPercent() const;

    /** @return Минимальная выплата. */
    const Money& minimumPayout() const;

    /**
     * @brief Выплата курьеру за заказ.
     * @param orderTotal Сумма заказа.
     */
    Money payoutFor(const Money& orderTotal) const;

    /**
     * @brief Завершает назначение и платит курьеру.
     * @param orderTotal Сумма заказа.
     * @throws InvalidDataException Если курьер не назначен.
     */
    void complete(const Money& orderTotal);

    /** @return true, если назначение завершено. */
    bool isCompleted() const;

private:
    std::string orderNumber_;
    std::shared_ptr<Courier> courier_;
    int payoutPercent_;
    Money minimumPayout_;
    bool completed_;
};

}
