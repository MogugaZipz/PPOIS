#include "delivery/CourierAssignment.h"

#include <utility>

#include "error/InvalidDataException.h"

namespace delivery
{

namespace
{

constexpr int kMinPayoutPercent = 1;
constexpr int kMaxPayoutPercent = 50;

} // namespace

CourierAssignment::CourierAssignment(std::string orderNumber, std::shared_ptr<Courier> courier,
                                     int payoutPercent, Money minimumPayout)
    : orderNumber_(std::move(orderNumber)),
      courier_(std::move(courier)),
      payoutPercent_(payoutPercent),
      minimumPayout_(minimumPayout),
      completed_(false)
{
    if (orderNumber_.empty())
    {
        throw InvalidDataException("Номер заказа назначения не может быть пустым");
    }
    if (courier_ == nullptr)
    {
        throw InvalidDataException("Назначению нужен курьер");
    }
    if (payoutPercent_ < kMinPayoutPercent || payoutPercent_ > kMaxPayoutPercent)
    {
        throw InvalidDataException("Процент выплаты должен быть от 1 до 50");
    }
}

const std::string& CourierAssignment::orderNumber() const
{
    return orderNumber_;
}

const std::shared_ptr<Courier>& CourierAssignment::courierPtr() const
{
    return courier_;
}

int CourierAssignment::payoutPercent() const
{
    return payoutPercent_;
}

const Money& CourierAssignment::minimumPayout() const
{
    return minimumPayout_;
}

Money CourierAssignment::payoutFor(const Money& orderTotal) const
{
    const Money payout = orderTotal.percentOf(payoutPercent_);
    if (payout < minimumPayout_)
    {
        return minimumPayout_;
    }
    return payout;
}

void CourierAssignment::complete(const Money& orderTotal)
{
    if (courier_ == nullptr)
    {
        throw InvalidDataException("Курьер назначения потерян");
    }
    courier_->completeDelivery(payoutFor(orderTotal));
    completed_ = true;
}

bool CourierAssignment::isCompleted() const
{
    return completed_;
}

}
