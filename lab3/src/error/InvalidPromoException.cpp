#include "error/InvalidPromoException.h"

namespace delivery
{

InvalidPromoException::InvalidPromoException(const std::string& message)
    : DeliveryException(message)
{
}

}
