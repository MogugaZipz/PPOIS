#include "error/RestaurantNotFoundException.h"

namespace delivery
{

RestaurantNotFoundException::RestaurantNotFoundException(const std::string& message)
    : DeliveryException(message)
{
}

}
