#include "service/RatingService.h"

#include "error/InvalidDataException.h"
#include "order/OrderStatus.h"

namespace delivery
{

RatingService::RatingService()
    : processedReviews_(0)
{
}

void RatingService::rateRestaurant(const Order& order, int stars, const std::string& text)
{
    ensureDelivered(order);
    const Review review(order.customer().name(), stars, text);
    order.restaurantPtr()->addReview(review);
    processedReviews_ += 1;
}

void RatingService::rateCourier(const Order& order, int stars)
{
    ensureDelivered(order);
    if (!order.hasCourier())
    {
        throw InvalidDataException("У заказа нет курьера");
    }
    order.courierPtr()->addRating(stars);
    processedReviews_ += 1;
}

int RatingService::processedReviews() const
{
    return processedReviews_;
}

void RatingService::ensureDelivered(const Order& order)
{
    if (order.status() != OrderStatus::Delivered)
    {
        throw InvalidDataException("Оценить можно только доставленный заказ");
    }
}

}
