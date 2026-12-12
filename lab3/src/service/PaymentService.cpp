#include "service/PaymentService.h"

#include "error/InvalidDataException.h"
#include "error/OrderNotFoundException.h"
#include "order/OrderStatus.h"

namespace delivery
{

PaymentService::PaymentService()
    : payments_()
{
}

std::shared_ptr<Payment> PaymentService::payFor(const std::shared_ptr<Order>& order,
                                                PaymentMethod method, long long limitKopecks)
{
    if (payments_.count(order->number()) > 0)
    {
        throw InvalidDataException("Заказ уже оплачен");
    }
    auto payment = std::make_shared<Payment>(order->number(), order->total(), method);
    payment->authorize(limitKopecks);
    payments_[order->number()] = payment;
    return payment;
}

std::shared_ptr<Payment> PaymentService::paymentFor(const std::string& orderNumber) const
{
    const auto position = payments_.find(orderNumber);
    if (position == payments_.end())
    {
        throw OrderNotFoundException("Платёж для заказа не найден");
    }
    return position->second;
}

Invoice PaymentService::invoiceFor(const Order& order) const
{
    return Invoice(order.number(), order.items(), order.itemsTotal(), order.discountAmount(),
                   order.deliveryFee());
}

Refund PaymentService::refundFor(const std::shared_ptr<Order>& order, const std::string& reason)
{
    if (order->status() != OrderStatus::Cancelled)
    {
        throw InvalidDataException("Возврат возможен только за отменённый заказ");
    }
    std::shared_ptr<Payment> payment = paymentFor(order->number());
    Refund refund(order->number(), payment->amount(), reason);
    payment->markRefunded();
    refund.approve();
    return refund;
}

int PaymentService::paymentCount() const
{
    return static_cast<int>(payments_.size());
}

}
