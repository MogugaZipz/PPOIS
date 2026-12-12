#pragma once

#include <string>

#include "value/Money.h"

namespace delivery
{

/**
 * @brief Возврат денег за отменённый или испорченный заказ.
 *
 * Причина, сумма и состояние. Одобрение и отклонение меняют
 * состояние однократно.
 */
class Refund
{
public:
    /**
     * @brief Создаёт заявку на возврат.
     * @param orderNumber Номер заказа.
     * @param amount Сумма возврата.
     * @param reason Причина; не пустая.
     * @throws InvalidDataException Если номер или причина пусты,
     *         или сумма нулевая.
     */
    Refund(std::string orderNumber, Money amount, std::string reason);

    /** @return Номер заказа. */
    const std::string& orderNumber() const;

    /** @return Сумма возврата. */
    const Money& amount() const;

    /** @return Причина возврата. */
    const std::string& reason() const;

    /** @return true, если возврат одобрен. */
    bool isApproved() const;

    /** @return true, если возврат рассмотрен. */
    bool isProcessed() const;

    /**
     * @brief Одобряет возврат.
     * @throws InvalidDataException Если возврат уже рассмотрен.
     */
    void approve();

    /**
     * @brief Отклоняет возврат.
     * @throws InvalidDataException Если возврат уже рассмотрен.
     */
    void reject();

private:
    std::string orderNumber_;
    Money amount_;
    std::string reason_;
    bool approved_;
    bool processed_;
};

}
