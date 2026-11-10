#include "scheduling/scheduling.h"

Ticket::Ticket(const std::string& number, const Appointment* appointment): number(number), appointment(appointment)
{
}

const std::string& Ticket::get_number() const
{
    return number;
}
