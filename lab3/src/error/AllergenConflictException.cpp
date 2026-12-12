#include "error/AllergenConflictException.h"

namespace delivery
{

AllergenConflictException::AllergenConflictException(const std::string& message)
    : DeliveryException(message)
{
}

}
