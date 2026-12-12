#include "error/EmptyCartException.h"

namespace delivery
{

EmptyCartException::EmptyCartException(const std::string& message)
    : DeliveryException(message)
{
}

}
