#pragma once

#include <memory>

#include "order/Order.h"
#include "restaurants/Restaurant.h"
#include "restaurants/Review.h"

namespace delivery
{

/**
 * @brief Сервис оценок: отзывы и звёзды.
 *
 * Отзыв о ресторане можно оставить только за доставленный заказ;
 * оценка курьера идёт курьеру заказа.
 */
class RatingService
{
public:
    /** @brief Сервис без обработанных отзывов. */
    RatingService();

    /**
     * @brief Оставляет отзыв о ресторане за заказ.
     * @param order Доставленный заказ.
     * @param stars Звёзды от 1 до 5.
     * @param text Текст отзыва; может быть пустым.
     * @throws InvalidDataException Если заказ не доставлен.
     */
    void rateRestaurant(const Order& order, int stars, const std::string& text);

    /**
     * @brief Оценивает курьера заказа.
     * @param order Заказ с назначенным курьером.
     * @param stars Звёзды от 1 до 5.
     * @throws InvalidDataException Если у заказа нет курьера.
     */
    void rateCourier(const Order& order, int stars);

    /** @brief Число обработанных отзывов. */
    int processedReviews() const;

private:
    void ensureDelivered(const Order& order);

    int processedReviews_;
};

}
