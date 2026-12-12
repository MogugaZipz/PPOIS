#include "error/DuplicateCustomerException.h"

namespace delivery
{

DuplicateCustomerException::DuplicateCustomerException(const std::string& message)
    : DeliveryException(message)
{
}

}
