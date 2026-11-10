#include "exceptions.h"
#include "scheduling/scheduling.h"

ElectronicQueue::ElectronicQueue(Cabinet* cabinet): cabinet(cabinet), called_count(0)
{
}

void ElectronicQueue::check_in(const Ticket& ticket)
{
    tickets.push_back(ticket);
}

Ticket ElectronicQueue::call_next()
{
    if (tickets.empty())
    {
        throw NotFoundException("Очередь пуста");
    }
    Ticket next = tickets.front();
    tickets.pop_front();
    ++called_count;
    return next;
}

int ElectronicQueue::position_of(const std::string& ticket_number) const
{
    for (std::size_t index = 0; index < tickets.size(); ++index)
    {
        if (tickets[index].get_number() == ticket_number)
        {
            return static_cast<int>(index) + 1;
        }
    }
    throw NotFoundException("Талона нет в очереди: " + ticket_number);
}
