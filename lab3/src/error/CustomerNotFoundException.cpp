#include "error/CustomerNotFoundException.h"

namespace delivery
{

CustomerNotFoundException::CustomerNotFoundException(const std::string& message)
    : DeliveryException(message)
{
}

}
