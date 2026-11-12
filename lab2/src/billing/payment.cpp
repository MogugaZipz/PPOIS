#include "billing/billing.h"
#include "exceptions.h"

Payment::Payment(int invoice_id, double amount, double due, PaymentMethod method):
    invoice_id(invoice_id), amount(amount), due(due), method(method)
{
}

Payment Payment::process(Invoice& invoice, double amount, PaymentMethod method, const DiscountPolicy& policy,
                         const Date& date)
{
    double due = invoice.total(policy, date);
    if (amount < due)
    {
        throw InvalidDataException("Внесённой суммы не хватает");
    }
    invoice.close(policy, date);
    return Payment(invoice.get_invoice_id(), amount, due, method);
}

double Payment::change() const
{
    return amount - due;
}

double Payment::get_due() const
{
    return due;
}
