#include "error/OrderNotFoundException.h"

namespace delivery
{

OrderNotFoundException::OrderNotFoundException(const std::string& message)
    : DeliveryException(message)
{
}

}
