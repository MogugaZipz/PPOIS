#include "menu/Ingredient.h"

#include <utility>

#include "error/InvalidDataException.h"

namespace delivery
{

Ingredient::Ingredient(std::string name, double weightGrams)
    : name_(std::move(name)),
      weightGrams_(weightGrams)
{
    if (name_.empty())
    {
        throw InvalidDataException("Название ингредиента не может быть пустым");
    }
    if (weightGrams_ <= 0.0)
    {
        throw InvalidDataException("Вес ингредиента должен быть положительным");
    }
}

const std::string& Ingredient::name() const
{
    return name_;
}

double Ingredient::weightGrams() const
{
    return weightGrams_;
}

bool Ingredient::operator==(const Ingredient& other) const
{
    return name_ == other.name_ && weightGrams_ == other.weightGrams_;
}

bool Ingredient::operator!=(const Ingredient& other) const
{
    return !(*this == other);
}

}
