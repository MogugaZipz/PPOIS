#include "menu/NutritionalValue.h"

#include "error/InvalidDataException.h"

namespace delivery
{

namespace
{

void requireNonNegative(double value)
{
    if (value < 0.0)
    {
        throw InvalidDataException("Пищевая ценность не может быть отрицательной");
    }
}

} // namespace

NutritionalValue::NutritionalValue()
    : calories_(0.0),
      proteins_(0.0),
      fats_(0.0),
      carbohydrates_(0.0)
{
}

NutritionalValue::NutritionalValue(double calories, double proteins, double fats, double carbohydrates)
    : calories_(calories),
      proteins_(proteins),
      fats_(fats),
      carbohydrates_(carbohydrates)
{
    requireNonNegative(calories_);
    requireNonNegative(proteins_);
    requireNonNegative(fats_);
    requireNonNegative(carbohydrates_);
}

double NutritionalValue::calories() const
{
    return calories_;
}

double NutritionalValue::proteins() const
{
    return proteins_;
}

double NutritionalValue::fats() const
{
    return fats_;
}

double NutritionalValue::carbohydrates() const
{
    return carbohydrates_;
}

NutritionalValue NutritionalValue::forWeight(double weightGrams) const
{
    requireNonNegative(weightGrams);
    const double factor = weightGrams / 100.0;
    return NutritionalValue(calories_ * factor, proteins_ * factor, fats_ * factor,
                            carbohydrates_ * factor);
}

NutritionalValue NutritionalValue::plus(const NutritionalValue& other) const
{
    return NutritionalValue(calories_ + other.calories_, proteins_ + other.proteins_,
                            fats_ + other.fats_, carbohydrates_ + other.carbohydrates_);
}

bool NutritionalValue::operator==(const NutritionalValue& other) const
{
    return calories_ == other.calories_ && proteins_ == other.proteins_ && fats_ == other.fats_
        && carbohydrates_ == other.carbohydrates_;
}

bool NutritionalValue::operator!=(const NutritionalValue& other) const
{
    return !(*this == other);
}

}
