#include "error/CourierNotFoundException.h"

namespace delivery
{

CourierNotFoundException::CourierNotFoundException(const std::string& message)
    : DeliveryException(message)
{
}

}
