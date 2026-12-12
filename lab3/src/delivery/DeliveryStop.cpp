#include "delivery/DeliveryStop.h"

namespace delivery
{

DeliveryStop::DeliveryStop(GeoPoint point, int plannedMinute)
    : point_(point),
      plannedMinute_(plannedMinute)
{
}

const GeoPoint& DeliveryStop::point() const
{
    return point_;
}

int DeliveryStop::plannedMinute() const
{
    return plannedMinute_;
}

bool DeliveryStop::operator==(const DeliveryStop& other) const
{
    return point_ == other.point_ && plannedMinute_ == other.plannedMinute_;
}

bool DeliveryStop::operator!=(const DeliveryStop& other) const
{
    return !(*this == other);
}

}
