#include <algorithm>
#include "billing/billing.h"
#include "exceptions.h"
#include "patients/patients.h"

Invoice::Invoice(int invoice_id, Patient* patient): invoice_id(invoice_id), patient(patient), paid(false)
{
}

void Invoice::add_service(const MedicalService& service)
{
    if (paid)
    {
        throw InvoiceAlreadyPaidException("Счёт уже оплачен");
    }
    services.push_back(service);
}

double Invoice::total(const DiscountPolicy& policy, const Date& date) const
{
    if (paid)
    {
        return 0.0;
    }
    double discounted = discounted_sum(policy);
    if (!patient->has_valid_insurance_on(date))
    {
        return discounted;
    }
    return discounted - std::min(discounted, patient->get_insurance().remaining_coverage());
}

void Invoice::close(const DiscountPolicy& policy, const Date& date)
{
    if (paid)
    {
        throw InvoiceAlreadyPaidException("Счёт уже оплачен");
    }
    if (patient->has_valid_insurance_on(date))
    {
        patient->get_insurance().cover(discounted_sum(policy), date);
    }
    paid = true;
}

int Invoice::get_invoice_id() const
{
    return invoice_id;
}

double Invoice::discounted_sum(const DiscountPolicy& policy) const
{
    double sum = 0.0;
    for (const MedicalService& service : services)
    {
        sum += service.get_price();
    }
    return policy.apply(sum, *patient);
}
