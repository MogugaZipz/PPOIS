#pragma once

#include <string>
#include <vector>

#include "order/OrderItem.h"
#include "value/Money.h"

namespace delivery
{

/**
 * @brief Счёт за заказ.
 *
 * Строки по позициям, доставка, скидка и итог. Счёт печатается
 * только для существующего итога.
 */
class Invoice
{
public:
    /**
     * @brief Создаёт счёт за заказ.
     * @param orderNumber Номер заказа.
     * @param items Позиции счёта.
     * @param itemsSubtotal Сумма позиций.
     * @param discount Скидка в деньгах.
     * @param deliveryFee Плата за доставку.
     * @throws InvalidDataException Если номер пуст или нет позиций.
     */
    Invoice(std::string orderNumber, std::vector<OrderItem> items, Money itemsSubtotal,
            Money discount, Money deliveryFee);

    /** @return Номер заказа счёта. */
    const std::string& orderNumber() const;

    /** @return Строки счёта. */
    const std::vector<OrderItem>& items() const;

    /** @return Сумма позиций. */
    const Money& itemsSubtotal() const;

    /** @return Скидка. */
    const Money& discount() const;

    /** @return Плата за доставку. */
    const Money& deliveryFee() const;

    /** @return Итог к оплате. */
    Money total() const;

    /** @return Число строк счёта. */
    std::size_t lineCount() const;

    bool operator==(const Invoice& other) const;
    bool operator!=(const Invoice& other) const;

private:
    std::string orderNumber_;
    std::vector<OrderItem> items_;
    Money itemsSubtotal_;
    Money discount_;
    Money deliveryFee_;
};

}
