# Lab 3 — Food Delivery System

An in-memory food delivery service: restaurants with weekly schedules, menus and
combo offers, customers (regular and corporate with spending limits and contract
discounts), couriers with vehicles and work radius, orders moving along a strict
status conveyor (New → Confirmed → Cooking → Ready → Assigned → PickedUp →
Delivered, cancellation only before cooking), promo codes, loyalty points,
payments with refunds, delivery zones with fees, courier payouts, delivery
routes and tracking, reviews and ratings, dish search and management reports.

## Domain model metrics

| Metric | Value | Required |
| --- | --- | --- |
| Classes (without exceptions) | 51 | >= 50 |
| Exception classes | 16 | >= 12 |
| Fields | 163 | >= 150 |
| Meaningful methods | 257 | >= 100 |
| Associations | 102 | >= 30 |

Recount: `python3 lab3/tools/metrics.py`.

## Class reference

### Value objects

| Class | Fields | Methods | Associated classes |
| --- | --- | --- | --- |
| `Address` | `city_`, `street_`, `house_`, `apartment_` | `hasApartment`, `operator==`, `operator!=`, `operator<<` | — |
| `ContactInfo` | `phone_`, `email_` | `operator==`, `operator!=` | — |
| `GeoPoint` | `latitude_`, `longitude_` | `distanceTo`, `operator==`, `operator!=` | — |
| `Money` | `kopecks_` | `fromRubles`, `fromKopecks`, `isZero`, `plus`, `minus`, `minusOrZero`, `percentOf`, `operator<`, `operator==`, `operator!=`, `operator<<` | — |
| `Rating` | `sum_`, `count_` | `addVote`, `average`, `operator==`, `operator!=` | — |
| `TimeInterval` | `startMinutes_`, `endMinutes_` | `isClosed`, `duration`, `contains`, `overlaps`, `operator==`, `operator!=` | — |
| `WorkingHours` | `days_` | `day`, `isOpenAt`, `workingDayCount`, `operator==`, `operator!=`, `requireValidDay` | TimeInterval |

### Menu and dishes

| Class | Fields | Methods | Associated classes |
| --- | --- | --- | --- |
| `AllergenInfo` | `allergens_` | `add`, `contains`, `isEmpty`, `size`, `conflictsWith`, `operator==`, `operator!=` | — |
| `ComboOffer` | `name_`, `discountPercent_`, `dishes_` | `addDish`, `dishCount`, `containsDish`, `totalPrice`, `operator==`, `operator!=` | Dish, Money |
| `Dish` | `name_`, `category_`, `price_`, `weightGrams_`, `nutrition_`, `allergens_`, `spicyLevel_`, `isVegetarian_`, `ingredients_` | `addIngredient`, `portionNutrition`, `operator==`, `operator!=` | AllergenInfo, Ingredient, Money, NutritionalValue |
| `Ingredient` | `name_`, `weightGrams_` | `operator==`, `operator!=` | — |
| `Menu` | `items_` | `addDish`, `removeDish`, `findItem`, `findItem`, `containsDish`, `itemsByCategory`, `availableItems`, `size`, `isEmpty`, `availableCount`, `findIterator`, `findIterator` | Dish, MenuItem |
| `MenuItem` | `dish_`, `available_` | `price`, `isAvailable`, `markSoldOut`, `operator==`, `operator!=` | Dish, Money |
| `NutritionalValue` | `calories_`, `proteins_`, `fats_`, `carbohydrates_` | `forWeight`, `plus`, `operator==`, `operator!=` | — |

### Restaurants

| Class | Fields | Methods | Associated classes |
| --- | --- | --- | --- |
| `Kitchen` | `stations_`, `queue_` | `addStation`, `acceptOrder`, `completeOrder`, `queueLength`, `findStation`, `findStation`, `totalBusy` | KitchenStation |
| `KitchenStation` | `type_`, `capacity_`, `busyCount_` | `freeCount`, `occupy`, `release`, `hasFreePlace` | — |
| `Restaurant` | `name_`, `address_`, `location_`, `hours_`, `status_`, `menu_`, `combos_`, `zones_`, `kitchen_`, `reviews_`, `rating_` | `open`, `pause`, `isOpenAt`, `addDish`, `removeDish`, `addCombo`, `addZone`, `deliveryFeeFor`, `deliversTo`, `addReview`, `operator==`, `operator!=` | Address, ComboOffer, DeliveryZone, Dish, GeoPoint, Kitchen, Menu, Money, Rating, Review, WorkingHours |
| `Review` | `authorName_`, `stars_`, `text_` | `hasText`, `operator==`, `operator!=` | — |

### People

| Class | Fields | Methods | Associated classes |
| --- | --- | --- | --- |
| `CorporateCustomer` | `companyName_`, `contractDiscountPercent_`, `monthlyLimitKopecks_`, `spentThisMonthKopecks_` | `chargeExpenses`, `loyaltyDiscountPercent` | Address, AllergenInfo, ContactInfo, GeoPoint, Money |
| `Courier` | `name_`, `contact_`, `vehicle_`, `maxDistanceKm_`, `status_`, `earnings_`, `completedDeliveries_`, `rating_` | `canServe`, `assignToDelivery`, `completeDelivery`, `addRating`, `operator==`, `operator!=` | ContactInfo, GeoPoint, Money, Rating, Vehicle |
| `Customer` | `name_`, `contact_`, `address_`, `location_`, `allergies_`, `completedOrders_`, `loyaltyPoints_` | `hasAllergyConflict`, `recordCompletedOrder`, `loyaltyDiscountPercent`, `addLoyaltyPoints`, `operator==`, `operator!=`, `loyaltySteps` | Address, AllergenInfo, ContactInfo, GeoPoint |
| `Vehicle` | `type_`, `maxWeightKg_`, `plate_` | `canCarry`, `operator==`, `operator!=` | — |

### Orders

| Class | Fields | Methods | Associated classes |
| --- | --- | --- | --- |
| `Cart` | `items_` | `addItem`, `removeItem`, `clear`, `isEmpty`, `size`, `itemsTotal`, `totalWeightGrams`, `collectAllergens`, `findItem`, `findItem` | AllergenInfo, Dish, Money, OrderItem |
| `Order` | `number_`, `customer_`, `restaurant_`, `items_`, `deliveryAddress_`, `deliveryPoint_`, `deliveryWindow_`, `placedAtMinute_`, `status_`, `history_`, `courier_`, `deliveryFee_`, `discountPercent_` | `customerPtr`, `restaurantPtr`, `isTransitionAllowed`, `changeStatus`, `cancel`, `assignCourier`, `courierPtr`, `hasCourier`, `applyDiscount`, `itemsTotal`, `discountAmount`, `total`, `totalWeightGrams`, `operator==`, `operator!=` | Address, Courier, Customer, GeoPoint, Money, OrderHistory, OrderItem, Restaurant, TimeInterval |
| `OrderHistory` | `entries_` | `record`, `size`, `findTransitionTo`, `wasCancelled`, `lastEntry` | OrderHistoryEntry |
| `OrderHistoryEntry` | `from_`, `to_`, `atMinute_` | `operator==`, `operator!=` | — |
| `OrderItem` | `dish_`, `quantity_`, `comment_` | `hasComment`, `subtotal`, `totalWeightGrams`, `operator==`, `operator!=` | Dish, Money |
| `PromoCode` | `code_`, `discountPercent_`, `minOrderKopecks_`, `usageLimit_`, `usedCount_` | `minOrder`, `requireApplicableTo`, `discountFor`, `markUsed`, `operator==`, `operator!=` | Money |

### Payments

| Class | Fields | Methods | Associated classes |
| --- | --- | --- | --- |
| `DiscountPolicy` | `maxTotalPercent_` | `combine`, `isApplicable` | — |
| `Invoice` | `orderNumber_`, `items_`, `itemsSubtotal_`, `discount_`, `deliveryFee_` | `total`, `lineCount`, `operator==`, `operator!=` | Money, OrderItem |
| `LoyaltyProgram` | `pointsPerRuble_`, `maxRedeemPercent_` | `pointsFor`, `maxRedeemFor` | Money |
| `Payment` | `orderNumber_`, `amount_`, `method_`, `status_` | `authorize`, `markRefunded`, `operator==`, `operator!=` | Money |
| `Refund` | `orderNumber_`, `amount_`, `reason_`, `approved_`, `processed_` | `isApproved`, `isProcessed`, `approve`, `reject` | Money |

### Delivery

| Class | Fields | Methods | Associated classes |
| --- | --- | --- | --- |
| `CourierAssignment` | `orderNumber_`, `courier_`, `payoutPercent_`, `minimumPayout_`, `completed_` | `courierPtr`, `payoutFor`, `complete`, `isCompleted` | Courier, Money |
| `DeliveryRoute` | `orderNumber_`, `stops_` | `stopCount`, `lengthKm`, `estimatedMinutes`, `operator==`, `operator!=` | DeliveryStop |
| `DeliveryStop` | `point_`, `plannedMinute_` | `operator==`, `operator!=` | GeoPoint |
| `DeliveryTracking` | `orderNumber_`, `events_` | `addEvent`, `eventCount`, `lastEvent` | — |
| `DeliveryZone` | `name_`, `center_`, `radiusKm_`, `fee_` | `contains`, `operator==`, `operator!=` | GeoPoint, Money |

### Services

| Class | Fields | Methods | Associated classes |
| --- | --- | --- | --- |
| `DeliveryService` | `couriers_`, `payoutPercent_`, `minimumPayout_`, `assignments_`, `routes_`, `tracking_`, `completedCount_` | `assignCourier`, `pickup`, `deliver`, `routeFor`, `trackingFor`, `assignmentFor`, `activeAssignments`, `completedDeliveries` | CourierAssignment, CourierRegistry, DeliveryRoute, DeliveryTracking, Money, Order |
| `LoyaltyService` | `program_` | `awardFor` | LoyaltyProgram, Order |
| `Notification` | `recipientPhone_`, `message_`, `atMinute_` | `operator==`, `operator!=` | — |
| `NotificationService` | `sent_` | `notifyStatus`, `notify`, `forRecipient`, `sentCount`, `messageForStatus` | Notification, Order |
| `OrderService` | `customers_`, `restaurants_`, `promos_`, `discountPolicy_`, `orders_`, `nextNumber_`, `currentDay_` | `confirm`, `startCooking`, `markReady`, `cancel`, `findByNumber`, `size`, `applyDiscounts`, `requireValidDay` | Cart, Customer, CustomerRegistry, DiscountPolicy, Order, PromoRegistry, Restaurant, RestaurantRegistry, TimeInterval |
| `PaymentService` | `payments_` | `paymentFor`, `invoiceFor`, `refundFor`, `paymentCount` | Invoice, Order, Payment, Refund |
| `RatingService` | `processedReviews_` | `rateRestaurant`, `rateCourier`, `ensureDelivered` | Order |
| `ReportService` | `orders_` | `orderCount`, `deliveredCount`, `cancelledCount`, `revenue`, `averageOrderTotal`, `ordersByStatus`, `ordersByRestaurant`, `topRestaurant` | Money, Order |
| `SearchService` | `restaurants_`, `queryCount_` | `restaurantsDeliveringTo`, `vegetarianDishes` | AllergenInfo, Dish, GeoPoint, Money, Restaurant, RestaurantRegistry |

### Registries

| Class | Fields | Methods | Associated classes |
| --- | --- | --- | --- |
| `CourierRegistry` | `couriers_` | `registerCourier`, `findByName`, `availableCouriers`, `size`, `clear` | Courier |
| `CustomerRegistry` | `customers_` | `registerCustomer`, `findByPhone`, `containsPhone`, `size`, `clear` | Customer |
| `PromoRegistry` | `promos_` | `addPromo`, `findByCode`, `findByCode`, `size`, `clear` | PromoCode |
| `RestaurantRegistry` | `restaurants_` | `registerRestaurant`, `findByName`, `deliveringTo`, `size`, `clear` | GeoPoint, Restaurant |

### Exceptions (16)

| Class | Base |
| --- | --- |
| `AllergenConflictException` | `DeliveryException` |
| `CourierNotFoundException` | `DeliveryException` |
| `CustomerNotFoundException` | `DeliveryException` |
| `DeliveryException` | `DeliveryException` |
| `DishNotFoundException` | `DeliveryException` |
| `DuplicateCustomerException` | `DeliveryException` |
| `EmptyCartException` | `DeliveryException` |
| `InvalidDataException` | `DeliveryException` |
| `InvalidPromoException` | `DeliveryException` |
| `NoAvailableCourierException` | `DeliveryException` |
| `OrderNotFoundException` | `DeliveryException` |
| `OrderStatusConflictException` | `DeliveryException` |
| `OutOfDeliveryZoneException` | `DeliveryException` |
| `PaymentDeclinedException` | `DeliveryException` |
| `RestaurantClosedException` | `DeliveryException` |
| `RestaurantNotFoundException` | `DeliveryException` |

## Build

```sh
cmake -S lab3 -B build
cmake --build build
./build/lab3_app
```

## Tests

```sh
ctest --test-dir build --output-on-failure
```

113 unit tests cover every package: value objects, menu management, restaurants,
people, the order state machine, payments and refunds, delivery, services,
registries and the exception hierarchy.

## Coverage

```sh
cmake -S lab3 -B build-cov -DENABLE_COVERAGE=ON
cmake --build build-cov
ctest --test-dir build-cov
gcovr --root . --filter 'lab3/src/' --fail-under-line 90 --print-summary build-cov
```

## Static analysis

```sh
cppcheck --enable=warning,style --error-exitcode=1 \
         --suppress=missingIncludeSystem lab3/src lab3/include
```

## Documentation

```sh
cd lab3 && doxygen Doxyfile
```

The result is `lab3/docs/html/index.html`.

## Console menu

The console application starts with demo data (two restaurants, two customers,
two couriers and the WELCOME promo code) and accepts commands until `exit`.

```
> cart-add Пепперони 2
Добавлено в корзину: Пепперони
> order +375291234567 PizzaMafia WELCOME
Заказ ORD-1 оформлен, итого: 42.70 руб.
> confirm ORD-1
Заказ ORD-1: подтверждён
> cook ORD-1
Заказ ORD-1: готовится
> ready ORD-1
Заказ ORD-1: приготовлен
> assign ORD-1
Курьер Алексей назначен на ORD-1
> pickup ORD-1
Заказ ORD-1: в пути
> deliver ORD-1
Заказ ORD-1: доставлен
> pay ORD-1 card
Оплата 36.40 руб. принята
> rate ORD-1 5
Спасибо за оценку
> report
Заказов: 1, доставлено: 1, отменено: 0
Выручка: 36.40 руб., средний чек: 36.40 руб.
> exit
```

The full command list is printed by `help`.

## Design notes

* **State machine.** The order status conveyor is validated by
  `Order::isTransitionAllowed` and every transition is journaled in
  `OrderHistory`; cancellation is impossible once cooking started
  (`OrderStatusConflictException`).
* **Polymorphic customers.** `CorporateCustomer` overrides the loyalty discount
  with a contract discount and enforces a monthly spending limit; orders keep a
  `shared_ptr<Customer>` so the virtual override works without slicing.
* **Money as a value object.** All amounts live in kopecks; percent discounts
  round up so the service never loses a kopeck.
* **Zones instead of a flat fee.** Each restaurant owns delivery zones (center
  + radius + fee); an address outside every zone rejects the order
  (`OutOfDeliveryZoneException`).
* **Courier payouts.** `DeliveryService` picks the first available courier whose
  vehicle carries the order weight and whose radius covers the route; the payout
  is a percentage of the order with a minimum floor.
* **CLI is only input-output.** `ConsoleMenu` wires the registries and services
  together and prints results; all domain rules stay in the model.
