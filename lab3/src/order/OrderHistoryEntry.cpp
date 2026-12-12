#include "order/OrderHistoryEntry.h"

namespace delivery
{

OrderHistoryEntry::OrderHistoryEntry(OrderStatus from, OrderStatus to, int atMinute)
    : from_(from),
      to_(to),
      atMinute_(atMinute)
{
}

OrderStatus OrderHistoryEntry::from() const
{
    return from_;
}

OrderStatus OrderHistoryEntry::to() const
{
    return to_;
}

int OrderHistoryEntry::atMinute() const
{
    return atMinute_;
}

bool OrderHistoryEntry::operator==(const OrderHistoryEntry& other) const
{
    return from_ == other.from_ && to_ == other.to_ && atMinute_ == other.atMinute_;
}

bool OrderHistoryEntry::operator!=(const OrderHistoryEntry& other) const
{
    return !(*this == other);
}

}
