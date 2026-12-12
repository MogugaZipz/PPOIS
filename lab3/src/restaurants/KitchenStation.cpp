#include "restaurants/KitchenStation.h"

#include "error/InvalidDataException.h"

namespace delivery
{

KitchenStation::KitchenStation(StationType type, int capacity)
    : type_(type),
      capacity_(capacity),
      busyCount_(0)
{
    if (capacity_ <= 0)
    {
        throw InvalidDataException("Вместимость станции должна быть положительной");
    }
}

StationType KitchenStation::type() const
{
    return type_;
}

int KitchenStation::capacity() const
{
    return capacity_;
}

int KitchenStation::busyCount() const
{
    return busyCount_;
}

int KitchenStation::freeCount() const
{
    return capacity_ - busyCount_;
}

void KitchenStation::occupy()
{
    if (!hasFreePlace())
    {
        throw InvalidDataException("Станция заполнена");
    }
    busyCount_ += 1;
}

void KitchenStation::release()
{
    if (busyCount_ == 0)
    {
        throw InvalidDataException("Станция пуста");
    }
    busyCount_ -= 1;
}

bool KitchenStation::hasFreePlace() const
{
    return freeCount() > 0;
}

}
