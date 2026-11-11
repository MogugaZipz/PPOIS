#include <string>
#include "staff/staff.h"

Receptionist::Receptionist(const Employee& employee, int window_number):
    Employee(employee), window_number(window_number), tickets_issued(0)
{
}

Ticket Receptionist::issue_ticket(const Appointment& appointment)
{
    ++tickets_issued;
    std::string number = std::to_string(window_number) + "-" + std::to_string(tickets_issued);
    return Ticket(number, &appointment);
}
