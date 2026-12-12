#include <string>

#include <gtest/gtest.h>

#include "error/DishNotFoundException.h"
#include "error/InvalidDataException.h"
#include "helpers.h"
#include "menu/AllergenInfo.h"
#include "menu/ComboOffer.h"
#include "menu/Dish.h"
#include "menu/Ingredient.h"
#include "menu/MenuItem.h"
#include "menu/Menu.h"
#include "menu/NutritionalValue.h"

TEST(NutritionalValueTest, StoresAndValidates)
{
    const delivery::NutritionalValue value(150.0, 8.0, 5.0, 20.0);
    EXPECT_DOUBLE_EQ(value.calories(), 150.0);
    EXPECT_DOUBLE_EQ(value.proteins(), 8.0);
    EXPECT_DOUBLE_EQ(value.fats(), 5.0);
    EXPECT_DOUBLE_EQ(value.carbohydrates(), 20.0);
    EXPECT_THROW(delivery::NutritionalValue(-1, 0, 0, 0), delivery::InvalidDataException);
    EXPECT_THROW(delivery::NutritionalValue(0, -1, 0, 0), delivery::InvalidDataException);
    EXPECT_THROW(delivery::NutritionalValue(0, 0, -1, 0), delivery::InvalidDataException);
    EXPECT_THROW(delivery::NutritionalValue(0, 0, 0, -1), delivery::InvalidDataException);
}

TEST(NutritionalValueTest, ForWeightAndPlus)
{
    const delivery::NutritionalValue value(100.0, 10.0, 1.0, 20.0);
    const delivery::NutritionalValue portion = value.forWeight(200.0);
    EXPECT_DOUBLE_EQ(portion.calories(), 200.0);
    EXPECT_THROW(value.forWeight(-1.0), delivery::InvalidDataException);
    const delivery::NutritionalValue sum = value.plus(delivery::NutritionalValue(1.0, 1.0, 1.0, 1.0));
    EXPECT_DOUBLE_EQ(sum.proteins(), 11.0);
    EXPECT_TRUE(value == delivery::NutritionalValue(100.0, 10.0, 1.0, 20.0));
    EXPECT_TRUE(value != portion);
}

TEST(AllergenInfoTest, AddIgnoresDuplicates)
{
    delivery::AllergenInfo info;
    EXPECT_TRUE(info.isEmpty());
    info.add(delivery::Allergen::Nuts);
    info.add(delivery::Allergen::Nuts);
    EXPECT_EQ(info.size(), 1);
    EXPECT_TRUE(info.contains(delivery::Allergen::Nuts));
    EXPECT_FALSE(info.contains(delivery::Allergen::Fish));
}

TEST(AllergenInfoTest, ConflictsAndEquality)
{
    const delivery::AllergenInfo nuts({delivery::Allergen::Nuts, delivery::Allergen::Gluten});
    const delivery::AllergenInfo gluten({delivery::Allergen::Gluten});
    const delivery::AllergenInfo fish({delivery::Allergen::Fish});
    EXPECT_TRUE(nuts.conflictsWith(gluten));
    EXPECT_FALSE(nuts.conflictsWith(fish));
    EXPECT_FALSE(nuts.isEmpty());
    EXPECT_EQ(nuts.allergens().size(), 2);
    EXPECT_TRUE(gluten == delivery::AllergenInfo({delivery::Allergen::Gluten}));
    EXPECT_TRUE(gluten != fish);
}

TEST(IngredientTest, StoresAndValidates)
{
    const delivery::Ingredient ingredient("Томат", 120.0);
    EXPECT_EQ(ingredient.name(), "Томат");
    EXPECT_DOUBLE_EQ(ingredient.weightGrams(), 120.0);
    EXPECT_THROW(delivery::Ingredient("", 10.0), delivery::InvalidDataException);
    EXPECT_THROW(delivery::Ingredient("Томат", 0.0), delivery::InvalidDataException);
    EXPECT_TRUE(ingredient == delivery::Ingredient("Томат", 120.0));
    EXPECT_TRUE(ingredient != delivery::Ingredient("Томат", 130.0));
}

TEST(DishTest, StoresFieldsAndValidates)
{
    const delivery::Dish dish = delivery::Dish::simple(
        "Паста", delivery::DishCategory::Main, delivery::Money::fromRubles(12), 300.0,
        delivery::NutritionalValue(150.0, 8.0, 5.0, 20.0), delivery::AllergenInfo(), 1, true);
    EXPECT_EQ(dish.name(), "Паста");
    EXPECT_EQ(dish.category(), delivery::DishCategory::Main);
    EXPECT_EQ(dish.price().kopecks(), 1200);
    EXPECT_DOUBLE_EQ(dish.weightGrams(), 300.0);
    EXPECT_EQ(dish.spicyLevel(), 1);
    EXPECT_TRUE(dish.isVegetarian());
    EXPECT_THROW(delivery::Dish("", delivery::DishCategory::Main, delivery::Money::fromRubles(1),
                                300.0, delivery::NutritionalValue(), delivery::AllergenInfo(), 0,
                                true),
                 delivery::InvalidDataException);
    EXPECT_THROW(delivery::Dish("Паста", delivery::DishCategory::Main, delivery::Money::fromRubles(1),
                                0.0, delivery::NutritionalValue(), delivery::AllergenInfo(), 0,
                                true),
                 delivery::InvalidDataException);
    EXPECT_THROW(delivery::Dish("Паста", delivery::DishCategory::Main, delivery::Money::fromRubles(1),
                                300.0, delivery::NutritionalValue(), delivery::AllergenInfo(), 4,
                                true),
                 delivery::InvalidDataException);
}

TEST(DishTest, IngredientsAndPortionNutrition)
{
    delivery::Dish dish = delivery::Dish::simple(
        "Паста", delivery::DishCategory::Main, delivery::Money::fromRubles(12), 200.0,
        delivery::NutritionalValue(100.0, 10.0, 5.0, 20.0), delivery::AllergenInfo(), 0, true);
    dish.addIngredient(delivery::Ingredient("Сыр", 50.0));
    ASSERT_EQ(dish.ingredients().size(), 1);
    EXPECT_EQ(dish.portionNutrition().calories(), 200.0);
    EXPECT_TRUE(dish == delivery::Dish::simple(
                            "Паста", delivery::DishCategory::Main, delivery::Money::fromRubles(12),
                            300.0, delivery::NutritionalValue(), delivery::AllergenInfo(), 0, true));
    EXPECT_TRUE(dish != delivery::Dish::simple(
                             "Суп", delivery::DishCategory::Main, delivery::Money::fromRubles(12),
                             300.0, delivery::NutritionalValue(), delivery::AllergenInfo(), 0,
                             true));
}

TEST(MenuItemTest, TracksAvailability)
{
    delivery::MenuItem item(delivery::testing::makeDish("Паста", 12));
    EXPECT_TRUE(item.isAvailable());
    EXPECT_EQ(item.price().kopecks(), 1200);
    item.markSoldOut();
    EXPECT_FALSE(item.isAvailable());
    item.setAvailable(true);
    EXPECT_TRUE(item.isAvailable());
    EXPECT_TRUE(item == delivery::MenuItem(delivery::testing::makeDish("Паста", 12)));
    EXPECT_TRUE(item != delivery::MenuItem(delivery::testing::makeDish("Суп", 12)));
}

TEST(MenuTest, AddRemoveAndFind)
{
    delivery::Menu menu;
    EXPECT_TRUE(menu.isEmpty());
    menu.addDish(delivery::testing::makeDish("Паста", 12));
    menu.addDish(delivery::testing::makeDish("Суп", 8, true));
    EXPECT_EQ(menu.size(), 2);
    EXPECT_THROW(menu.addDish(delivery::testing::makeDish("Паста", 12)),
                 delivery::InvalidDataException);
    EXPECT_NE(menu.findItem("Паста"), nullptr);
    EXPECT_EQ(menu.findItem("Ризотто"), nullptr);
    menu.removeDish("Паста");
    EXPECT_EQ(menu.size(), 1);
    EXPECT_THROW(menu.removeDish("Паста"), delivery::DishNotFoundException);
}

TEST(MenuTest, CategoriesAndAvailability)
{
    delivery::Menu menu;
    menu.addDish(delivery::testing::makeDish("Паста", 12));
    menu.addDish(delivery::Dish::simple(
        "Цезарь", delivery::DishCategory::Salad, delivery::Money::fromRubles(9), 200.0,
        delivery::NutritionalValue(), delivery::AllergenInfo(), 0, false));
    menu.findItem("Паста")->markSoldOut();
    EXPECT_EQ(menu.itemsByCategory(delivery::DishCategory::Salad).size(), 1);
    EXPECT_EQ(menu.itemsByCategory(delivery::DishCategory::Dessert).size(), 0);
    EXPECT_EQ(menu.availableItems().size(), 1);
    EXPECT_EQ(menu.availableCount(), 1);
    EXPECT_EQ(menu.items().size(), 2);
    EXPECT_TRUE(menu.containsDish("Цезарь"));
}

TEST(ComboOfferTest, PricesAndValidates)
{
    delivery::ComboOffer combo("Сет", 10);
    combo.addDish(delivery::testing::makeDish("Ролл-1", 10));
    combo.addDish(delivery::testing::makeDish("Ролл-2", 10));
    EXPECT_EQ(combo.dishCount(), 2);
    EXPECT_TRUE(combo.containsDish("Ролл-1"));
    EXPECT_FALSE(combo.containsDish("Ролл-3"));
    EXPECT_EQ(combo.totalPrice().kopecks(), 1800);
    EXPECT_THROW(delivery::ComboOffer("", 10).totalPrice(), delivery::InvalidDataException);
    EXPECT_THROW(delivery::ComboOffer("Сет", 0), delivery::InvalidDataException);
    EXPECT_THROW(delivery::ComboOffer("Сет", 51), delivery::InvalidDataException);
    EXPECT_THROW(delivery::ComboOffer("", 10), delivery::InvalidDataException);
    EXPECT_EQ(combo.name(), "Сет");
    EXPECT_EQ(combo.discountPercent(), 10);
    EXPECT_EQ(combo.dishes().size(), 2);
    EXPECT_TRUE(combo == delivery::ComboOffer("Сет", 10));
}
