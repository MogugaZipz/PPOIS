#include "payment/Payment.h"

#include <utility>

#include "error/InvalidDataException.h"
#include "error/PaymentDeclinedException.h"

namespace delivery
{

Payment::Payment(std::string orderNumber, Money amount, PaymentMethod method)
    : orderNumber_(std::move(orderNumber)),
      amount_(amount),
      method_(method),
      status_(PaymentStatus::Pending)
{
    if (orderNumber_.empty())
    {
        throw InvalidDataException("Номер заказа платежа не может быть пустым");
    }
    if (amount_.isZero())
    {
        throw InvalidDataException("Сумма платежа должна быть положительной");
    }
}

const std::string& Payment::orderNumber() const
{
    return orderNumber_;
}

const Money& Payment::amount() const
{
    return amount_;
}

PaymentMethod Payment::method() const
{
    return method_;
}

PaymentStatus Payment::status() const
{
    return status_;
}

void Payment::authorize(long long limitKopecks)
{
    if (amount_.kopecks() > limitKopecks)
    {
        status_ = PaymentStatus::Declined;
        throw PaymentDeclinedException("Сумма платежа выше доступного лимита");
    }
    status_ = PaymentStatus::Authorized;
}

void Payment::markRefunded()
{
    if (status_ != PaymentStatus::Authorized)
    {
        throw PaymentDeclinedException("Вернуть можно только авторизованный платёж");
    }
    status_ = PaymentStatus::Refunded;
}

bool Payment::operator==(const Payment& other) const
{
    return orderNumber_ == other.orderNumber_ && amount_ == other.amount_
        && method_ == other.method_;
}

bool Payment::operator!=(const Payment& other) const
{
    return !(*this == other);
}

}
