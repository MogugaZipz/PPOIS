#include "error/OutOfDeliveryZoneException.h"

namespace delivery
{

OutOfDeliveryZoneException::OutOfDeliveryZoneException(const std::string& message)
    : DeliveryException(message)
{
}

}
