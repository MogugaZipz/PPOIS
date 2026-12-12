#include <string>

#include <gtest/gtest.h>

#include "error/DeliveryException.h"
#include "error/InvalidDataException.h"
#include "error/EmptyCartException.h"
#include "error/DishNotFoundException.h"
#include "error/RestaurantNotFoundException.h"
#include "error/RestaurantClosedException.h"
#include "error/OutOfDeliveryZoneException.h"
#include "error/CourierNotFoundException.h"
#include "error/NoAvailableCourierException.h"
#include "error/OrderNotFoundException.h"
#include "error/OrderStatusConflictException.h"
#include "error/PaymentDeclinedException.h"
#include "error/InvalidPromoException.h"
#include "error/AllergenConflictException.h"
#include "error/DuplicateCustomerException.h"
#include "error/CustomerNotFoundException.h"

namespace
{
const std::string kDeliveryExceptionMessage = "сообщение DeliveryException";
const std::string kInvalidDataExceptionMessage = "сообщение InvalidDataException";
const std::string kEmptyCartExceptionMessage = "сообщение EmptyCartException";
const std::string kDishNotFoundExceptionMessage = "сообщение DishNotFoundException";
const std::string kRestaurantNotFoundExceptionMessage = "сообщение RestaurantNotFoundException";
const std::string kRestaurantClosedExceptionMessage = "сообщение RestaurantClosedException";
const std::string kOutOfDeliveryZoneExceptionMessage = "сообщение OutOfDeliveryZoneException";
const std::string kCourierNotFoundExceptionMessage = "сообщение CourierNotFoundException";
const std::string kNoAvailableCourierExceptionMessage = "сообщение NoAvailableCourierException";
const std::string kOrderNotFoundExceptionMessage = "сообщение OrderNotFoundException";
const std::string kOrderStatusConflictExceptionMessage = "сообщение OrderStatusConflictException";
const std::string kPaymentDeclinedExceptionMessage = "сообщение PaymentDeclinedException";
const std::string kInvalidPromoExceptionMessage = "сообщение InvalidPromoException";
const std::string kAllergenConflictExceptionMessage = "сообщение AllergenConflictException";
const std::string kDuplicateCustomerExceptionMessage = "сообщение DuplicateCustomerException";
const std::string kCustomerNotFoundExceptionMessage = "сообщение CustomerNotFoundException";
} // namespace

TEST(ErrorTest, DeliveryExceptionCarriesMessage)
{
    const delivery::DeliveryException error(kDeliveryExceptionMessage);
    EXPECT_EQ(std::string(error.what()), kDeliveryExceptionMessage);
}

TEST(ErrorTest, InvalidDataExceptionCarriesMessage)
{
    const delivery::InvalidDataException error(kInvalidDataExceptionMessage);
    EXPECT_EQ(std::string(error.what()), kInvalidDataExceptionMessage);
}

TEST(ErrorTest, EmptyCartExceptionCarriesMessage)
{
    const delivery::EmptyCartException error(kEmptyCartExceptionMessage);
    EXPECT_EQ(std::string(error.what()), kEmptyCartExceptionMessage);
}

TEST(ErrorTest, DishNotFoundExceptionCarriesMessage)
{
    const delivery::DishNotFoundException error(kDishNotFoundExceptionMessage);
    EXPECT_EQ(std::string(error.what()), kDishNotFoundExceptionMessage);
}

TEST(ErrorTest, RestaurantNotFoundExceptionCarriesMessage)
{
    const delivery::RestaurantNotFoundException error(kRestaurantNotFoundExceptionMessage);
    EXPECT_EQ(std::string(error.what()), kRestaurantNotFoundExceptionMessage);
}

TEST(ErrorTest, RestaurantClosedExceptionCarriesMessage)
{
    const delivery::RestaurantClosedException error(kRestaurantClosedExceptionMessage);
    EXPECT_EQ(std::string(error.what()), kRestaurantClosedExceptionMessage);
}

TEST(ErrorTest, OutOfDeliveryZoneExceptionCarriesMessage)
{
    const delivery::OutOfDeliveryZoneException error(kOutOfDeliveryZoneExceptionMessage);
    EXPECT_EQ(std::string(error.what()), kOutOfDeliveryZoneExceptionMessage);
}

TEST(ErrorTest, CourierNotFoundExceptionCarriesMessage)
{
    const delivery::CourierNotFoundException error(kCourierNotFoundExceptionMessage);
    EXPECT_EQ(std::string(error.what()), kCourierNotFoundExceptionMessage);
}

TEST(ErrorTest, NoAvailableCourierExceptionCarriesMessage)
{
    const delivery::NoAvailableCourierException error(kNoAvailableCourierExceptionMessage);
    EXPECT_EQ(std::string(error.what()), kNoAvailableCourierExceptionMessage);
}

TEST(ErrorTest, OrderNotFoundExceptionCarriesMessage)
{
    const delivery::OrderNotFoundException error(kOrderNotFoundExceptionMessage);
    EXPECT_EQ(std::string(error.what()), kOrderNotFoundExceptionMessage);
}

TEST(ErrorTest, OrderStatusConflictExceptionCarriesMessage)
{
    const delivery::OrderStatusConflictException error(kOrderStatusConflictExceptionMessage);
    EXPECT_EQ(std::string(error.what()), kOrderStatusConflictExceptionMessage);
}

TEST(ErrorTest, PaymentDeclinedExceptionCarriesMessage)
{
    const delivery::PaymentDeclinedException error(kPaymentDeclinedExceptionMessage);
    EXPECT_EQ(std::string(error.what()), kPaymentDeclinedExceptionMessage);
}

TEST(ErrorTest, InvalidPromoExceptionCarriesMessage)
{
    const delivery::InvalidPromoException error(kInvalidPromoExceptionMessage);
    EXPECT_EQ(std::string(error.what()), kInvalidPromoExceptionMessage);
}

TEST(ErrorTest, AllergenConflictExceptionCarriesMessage)
{
    const delivery::AllergenConflictException error(kAllergenConflictExceptionMessage);
    EXPECT_EQ(std::string(error.what()), kAllergenConflictExceptionMessage);
}

TEST(ErrorTest, DuplicateCustomerExceptionCarriesMessage)
{
    const delivery::DuplicateCustomerException error(kDuplicateCustomerExceptionMessage);
    EXPECT_EQ(std::string(error.what()), kDuplicateCustomerExceptionMessage);
}

TEST(ErrorTest, CustomerNotFoundExceptionCarriesMessage)
{
    const delivery::CustomerNotFoundException error(kCustomerNotFoundExceptionMessage);
    EXPECT_EQ(std::string(error.what()), kCustomerNotFoundExceptionMessage);
}

TEST(ErrorTest, SpecializedCaughtByBase)
{
    EXPECT_THROW(
        try { throw delivery::OrderNotFoundException("x"); }
        catch (const delivery::DeliveryException&) { throw; },
        delivery::DeliveryException);
}
