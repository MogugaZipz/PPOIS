#include "menu/Dish.h"

#include <utility>

#include "error/InvalidDataException.h"

namespace delivery
{

namespace
{

constexpr int kMaxSpicyLevel = 3;

} // namespace

Dish::Dish(std::string name, DishCategory category, Money price, double weightGrams,
           NutritionalValue nutrition, AllergenInfo allergens, int spicyLevel, bool isVegetarian)
    : name_(std::move(name)),
      category_(category),
      price_(price),
      weightGrams_(weightGrams),
      nutrition_(nutrition),
      allergens_(allergens),
      spicyLevel_(spicyLevel),
      isVegetarian_(isVegetarian),
      ingredients_()
{
    if (name_.empty())
    {
        throw InvalidDataException("Название блюда не может быть пустым");
    }
    if (weightGrams_ <= 0.0)
    {
        throw InvalidDataException("Вес блюда должен быть положительным");
    }
    if (spicyLevel_ < 0 || spicyLevel_ > kMaxSpicyLevel)
    {
        throw InvalidDataException("Острота должна быть от 0 до 3");
    }
}

Dish Dish::simple(std::string name, DishCategory category, Money price, double weightGrams,
                  NutritionalValue nutrition, AllergenInfo allergens, int spicyLevel,
                  bool isVegetarian)
{
    return Dish(std::move(name), category, price, weightGrams, nutrition, allergens, spicyLevel,
                isVegetarian);
}

void Dish::addIngredient(const Ingredient& ingredient)
{
    ingredients_.push_back(ingredient);
}

const std::string& Dish::name() const
{
    return name_;
}

DishCategory Dish::category() const
{
    return category_;
}

const Money& Dish::price() const
{
    return price_;
}

double Dish::weightGrams() const
{
    return weightGrams_;
}

const NutritionalValue& Dish::nutrition() const
{
    return nutrition_;
}

NutritionalValue Dish::portionNutrition() const
{
    return nutrition_.forWeight(weightGrams_);
}

const AllergenInfo& Dish::allergens() const
{
    return allergens_;
}

int Dish::spicyLevel() const
{
    return spicyLevel_;
}

bool Dish::isVegetarian() const
{
    return isVegetarian_;
}

const std::vector<Ingredient>& Dish::ingredients() const
{
    return ingredients_;
}

bool Dish::operator==(const Dish& other) const
{
    return name_ == other.name_ && price_ == other.price_ && category_ == other.category_;
}

bool Dish::operator!=(const Dish& other) const
{
    return !(*this == other);
}

}
