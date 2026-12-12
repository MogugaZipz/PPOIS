#include "billing/billing.h"
#include "exceptions.h"

PriceList::PriceList(const std::vector<MedicalService>& services): services(services)
{
}

void PriceList::add_service(const MedicalService& service)
{
    services.push_back(service);
}

const MedicalService& PriceList::find(const std::string& code) const
{
    for (const MedicalService& service : services)
    {
        if (service.get_code() == code)
        {
            return service;
        }
    }
    throw NotFoundException("Услуга не найдена: " + code);
}
