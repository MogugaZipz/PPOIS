#include "error/DeliveryException.h"

namespace delivery
{

DeliveryException::DeliveryException(const std::string& message)
    : std::runtime_error(message)
{
}

}
