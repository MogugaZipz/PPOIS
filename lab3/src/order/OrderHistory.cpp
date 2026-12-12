#include "order/OrderHistory.h"

#include "error/InvalidDataException.h"
#include <algorithm>

namespace delivery
{

OrderHistory::OrderHistory()
    : entries_()
{
}

void OrderHistory::record(OrderStatus from, OrderStatus to, int atMinute)
{
    entries_.push_back(OrderHistoryEntry(from, to, atMinute));
}

const std::vector<OrderHistoryEntry>& OrderHistory::entries() const
{
    return entries_;
}

std::size_t OrderHistory::size() const
{
    return entries_.size();
}

const OrderHistoryEntry* OrderHistory::findTransitionTo(OrderStatus status) const
{
    const auto position = std::find_if(entries_.begin(), entries_.end(),
        [status](const OrderHistoryEntry& entry) { return entry.to() == status; });
    if (position == entries_.end())
    {
        return nullptr;
    }
    return &*position;
}

bool OrderHistory::wasCancelled() const
{
    return findTransitionTo(OrderStatus::Cancelled) != nullptr;
}

const OrderHistoryEntry& OrderHistory::lastEntry() const
{
    if (entries_.empty())
    {
        throw InvalidDataException("Журнал заказа пуст");
    }
    return entries_.back();
}

}
