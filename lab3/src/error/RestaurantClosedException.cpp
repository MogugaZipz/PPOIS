#include "error/RestaurantClosedException.h"

namespace delivery
{

RestaurantClosedException::RestaurantClosedException(const std::string& message)
    : DeliveryException(message)
{
}

}
