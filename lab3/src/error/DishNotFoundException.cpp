#include "error/DishNotFoundException.h"

namespace delivery
{

DishNotFoundException::DishNotFoundException(const std::string& message)
    : DeliveryException(message)
{
}

}
