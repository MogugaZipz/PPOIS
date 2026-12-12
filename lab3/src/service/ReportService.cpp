#include "service/ReportService.h"

#include "error/InvalidDataException.h"
#include <algorithm>

namespace delivery
{

ReportService::ReportService(const std::vector<std::shared_ptr<Order>>& orders)
    : orders_(orders)
{
}

int ReportService::orderCount() const
{
    return static_cast<int>(orders_.size());
}

int ReportService::deliveredCount() const
{
    const auto count = std::count_if(orders_.begin(), orders_.end(),
        [](const std::shared_ptr<Order>& order) { return order->status() == OrderStatus::Delivered; });
    return static_cast<int>(count);
}

int ReportService::cancelledCount() const
{
    const auto count = std::count_if(orders_.begin(), orders_.end(),
        [](const std::shared_ptr<Order>& order) { return order->status() == OrderStatus::Cancelled; });
    return static_cast<int>(count);
}

Money ReportService::revenue() const
{
    Money total;
    for (const std::shared_ptr<Order>& order : orders_)
    {
        if (order->status() == OrderStatus::Delivered)
        {
            total = total.plus(order->total());
        }
    }
    return total;
}

Money ReportService::averageOrderTotal() const
{
    const int delivered = deliveredCount();
    if (delivered == 0)
    {
        throw InvalidDataException("Доставленных заказов нет");
    }
    return revenue().percentOf(100 / delivered);
}

std::map<OrderStatus, int> ReportService::ordersByStatus() const
{
    std::map<OrderStatus, int> result;
    for (const std::shared_ptr<Order>& order : orders_)
    {
        result[order->status()] += 1;
    }
    return result;
}

std::map<std::string, int> ReportService::ordersByRestaurant() const
{
    std::map<std::string, int> result;
    for (const std::shared_ptr<Order>& order : orders_)
    {
        result[order->restaurant().name()] += 1;
    }
    return result;
}

std::string ReportService::topRestaurant() const
{
    if (orders_.empty())
    {
        throw InvalidDataException("Заказов нет");
    }
    std::string top = orders_.front()->restaurant().name();
    int topCount = 0;
    const std::map<std::string, int> byRestaurant = ordersByRestaurant();
    for (const auto& entry : byRestaurant)
    {
        if (entry.second > topCount)
        {
            topCount = entry.second;
            top = entry.first;
        }
    }
    return top;
}

}
