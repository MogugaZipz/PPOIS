#include "error/NoAvailableCourierException.h"

namespace delivery
{

NoAvailableCourierException::NoAvailableCourierException(const std::string& message)
    : DeliveryException(message)
{
}

}
