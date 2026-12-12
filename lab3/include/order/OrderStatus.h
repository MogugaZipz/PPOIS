#pragma once

namespace delivery
{

/** @brief Статус заказа в конвейере доставки. */
enum class OrderStatus
{
    New,
    Confirmed,
    Cooking,
    Ready,
    Assigned,
    PickedUp,
    Delivered,
    Cancelled
};

}
