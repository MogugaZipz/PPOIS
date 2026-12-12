#include "error/InvalidDataException.h"

namespace delivery
{

InvalidDataException::InvalidDataException(const std::string& message)
    : DeliveryException(message)
{
}

}
