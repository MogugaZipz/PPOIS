#include "error/OrderStatusConflictException.h"

namespace delivery
{

OrderStatusConflictException::OrderStatusConflictException(const std::string& message)
    : DeliveryException(message)
{
}

}
