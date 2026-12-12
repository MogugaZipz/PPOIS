#include "value/GeoPoint.h"

#include <cmath>

#include "error/InvalidDataException.h"

namespace delivery
{

namespace
{

constexpr double kMaxLatitude = 90.0;
constexpr double kMaxLongitude = 180.0;
constexpr double kEarthRadiusKm = 6371.0;
constexpr double kPi = 3.14159265358979323846;
constexpr double kDegreeToRadian = kPi / 180.0;

} // namespace

GeoPoint::GeoPoint(double latitude, double longitude)
    : latitude_(latitude),
      longitude_(longitude)
{
    if (latitude < -kMaxLatitude || latitude > kMaxLatitude)
    {
        throw InvalidDataException("Широта вне диапазона от -90 до 90");
    }
    if (longitude < -kMaxLongitude || longitude > kMaxLongitude)
    {
        throw InvalidDataException("Долгота вне диапазона от -180 до 180");
    }
}

double GeoPoint::latitude() const
{
    return latitude_;
}

double GeoPoint::longitude() const
{
    return longitude_;
}

double GeoPoint::distanceTo(const GeoPoint& other) const
{
    const double lat1 = latitude_ * kDegreeToRadian;
    const double lat2 = other.latitude_ * kDegreeToRadian;
    const double deltaLat = (other.latitude_ - latitude_) * kDegreeToRadian;
    const double deltaLon = (other.longitude_ - longitude_) * kDegreeToRadian;
    const double sinLat = std::sin(deltaLat / 2.0);
    const double sinLon = std::sin(deltaLon / 2.0);
    const double a = sinLat * sinLat + std::cos(lat1) * std::cos(lat2) * sinLon * sinLon;
    const double c = 2.0 * std::atan2(std::sqrt(a), std::sqrt(1.0 - a));
    return kEarthRadiusKm * c;
}

bool GeoPoint::operator==(const GeoPoint& other) const
{
    return latitude_ == other.latitude_ && longitude_ == other.longitude_;
}

bool GeoPoint::operator!=(const GeoPoint& other) const
{
    return !(*this == other);
}

}
