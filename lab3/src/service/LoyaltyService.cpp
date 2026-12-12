#include "service/LoyaltyService.h"

#include "error/InvalidDataException.h"
#include "order/OrderStatus.h"

namespace delivery
{

LoyaltyService::LoyaltyService(const LoyaltyProgram& program)
    : program_(program)
{
}

int LoyaltyService::awardFor(const Order& order)
{
    if (order.status() != OrderStatus::Delivered)
    {
        throw InvalidDataException("Баллы начисляются только за доставленный заказ");
    }
    const int points = program_.pointsFor(order.total());
    order.customerPtr()->addLoyaltyPoints(points);
    return points;
}

const LoyaltyProgram& LoyaltyService::program() const
{
    return program_;
}

}
