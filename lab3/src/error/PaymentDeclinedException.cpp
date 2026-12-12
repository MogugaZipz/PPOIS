#include "error/PaymentDeclinedException.h"

namespace delivery
{

PaymentDeclinedException::PaymentDeclinedException(const std::string& message)
    : DeliveryException(message)
{
}

}
