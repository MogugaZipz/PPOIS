#include "payment/Refund.h"

#include <utility>

#include "error/InvalidDataException.h"

namespace delivery
{

Refund::Refund(std::string orderNumber, Money amount, std::string reason)
    : orderNumber_(std::move(orderNumber)),
      amount_(amount),
      reason_(std::move(reason)),
      approved_(false),
      processed_(false)
{
    if (orderNumber_.empty())
    {
        throw InvalidDataException("Номер заказа возврата не может быть пустым");
    }
    if (reason_.empty())
    {
        throw InvalidDataException("Причина возврата не может быть пустой");
    }
    if (amount_.isZero())
    {
        throw InvalidDataException("Сумма возврата должна быть положительной");
    }
}

const std::string& Refund::orderNumber() const
{
    return orderNumber_;
}

const Money& Refund::amount() const
{
    return amount_;
}

const std::string& Refund::reason() const
{
    return reason_;
}

bool Refund::isApproved() const
{
    return approved_;
}

bool Refund::isProcessed() const
{
    return processed_;
}

void Refund::approve()
{
    if (processed_)
    {
        throw InvalidDataException("Возврат уже рассмотрен");
    }
    processed_ = true;
    approved_ = true;
}

void Refund::reject()
{
    if (processed_)
    {
        throw InvalidDataException("Возврат уже рассмотрен");
    }
    processed_ = true;
}

}
