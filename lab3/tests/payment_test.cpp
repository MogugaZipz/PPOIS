#include <string>

#include <gtest/gtest.h>

#include "error/InvalidDataException.h"
#include "error/PaymentDeclinedException.h"
#include "helpers.h"
#include "order/OrderItem.h"
#include "payment/DiscountPolicy.h"
#include "payment/Invoice.h"
#include "payment/LoyaltyProgram.h"
#include "payment/Payment.h"
#include "payment/Refund.h"
#include "value/Money.h"

TEST(LoyaltyProgramTest, PointsAndRedeem)
{
    const delivery::LoyaltyProgram program(2, 10);
    EXPECT_EQ(program.pointsPerRuble(), 2);
    EXPECT_EQ(program.maxRedeemPercent(), 10);
    EXPECT_EQ(program.pointsFor(delivery::Money::fromRubles(25)), 50);
    EXPECT_EQ(program.maxRedeemFor(delivery::Money::fromRubles(25)).kopecks(), 250);
    EXPECT_THROW(delivery::LoyaltyProgram(-1, 10), delivery::InvalidDataException);
    EXPECT_THROW(delivery::LoyaltyProgram(1, 51), delivery::InvalidDataException);
    EXPECT_THROW(delivery::LoyaltyProgram(1, -1), delivery::InvalidDataException);
}

TEST(DiscountPolicyTest, CombinesWithCap)
{
    const delivery::DiscountPolicy policy(30);
    EXPECT_EQ(policy.maxTotalPercent(), 30);
    EXPECT_EQ(policy.combine(15, 20), 30);
    EXPECT_EQ(policy.combine(5, 10), 15);
    EXPECT_TRUE(policy.isApplicable(10));
    EXPECT_FALSE(policy.isApplicable(0));
    EXPECT_THROW(delivery::DiscountPolicy(51), delivery::InvalidDataException);
    EXPECT_THROW(delivery::DiscountPolicy(-1), delivery::InvalidDataException);
}

TEST(PaymentTest, AuthorizesWithinLimit)
{
    delivery::Payment payment("ORD-1", delivery::Money::fromRubles(10),
                              delivery::PaymentMethod::CardOnline);
    EXPECT_EQ(payment.orderNumber(), "ORD-1");
    EXPECT_EQ(payment.amount().kopecks(), 1000);
    EXPECT_EQ(payment.method(), delivery::PaymentMethod::CardOnline);
    EXPECT_EQ(payment.status(), delivery::PaymentStatus::Pending);
    payment.authorize(5000);
    EXPECT_EQ(payment.status(), delivery::PaymentStatus::Authorized);
    EXPECT_THROW(payment.authorize(500), delivery::PaymentDeclinedException);
    EXPECT_EQ(payment.status(), delivery::PaymentStatus::Declined);
}

TEST(PaymentTest, ValidatesAndRefunds)
{
    EXPECT_THROW(delivery::Payment("", delivery::Money::fromRubles(1),
                                   delivery::PaymentMethod::CashOnDelivery),
                 delivery::InvalidDataException);
    EXPECT_THROW(delivery::Payment("ORD-1", delivery::Money(),
                                   delivery::PaymentMethod::CashOnDelivery),
                 delivery::InvalidDataException);
    delivery::Payment payment("ORD-1", delivery::Money::fromRubles(10),
                              delivery::PaymentMethod::CashOnDelivery);
    EXPECT_THROW(payment.markRefunded(), delivery::PaymentDeclinedException);
    payment.authorize(100000);
    payment.markRefunded();
    EXPECT_EQ(payment.status(), delivery::PaymentStatus::Refunded);
    EXPECT_TRUE(payment == delivery::Payment("ORD-1", delivery::Money::fromRubles(10),
                                             delivery::PaymentMethod::CashOnDelivery));
    EXPECT_TRUE(payment != delivery::Payment("ORD-2", delivery::Money::fromRubles(10),
                                             delivery::PaymentMethod::CashOnDelivery));
}

TEST(InvoiceTest, CountsTotals)
{
    std::vector<delivery::OrderItem> items;
    items.push_back(delivery::OrderItem(delivery::testing::makeDish("Паста", 12), 2, ""));
    const delivery::Invoice invoice("ORD-1", items, delivery::Money::fromRubles(24),
                                    delivery::Money::fromRubles(2),
                                    delivery::Money::fromRubles(4));
    EXPECT_EQ(invoice.orderNumber(), "ORD-1");
    EXPECT_EQ(invoice.lineCount(), 1);
    EXPECT_EQ(invoice.total().kopecks(), 2600);
    EXPECT_EQ(invoice.itemsSubtotal().kopecks(), 2400);
    EXPECT_EQ(invoice.discount().kopecks(), 200);
    EXPECT_EQ(invoice.deliveryFee().kopecks(), 400);
    EXPECT_THROW(delivery::Invoice("", items, delivery::Money(), delivery::Money(),
                                   delivery::Money()),
                 delivery::InvalidDataException);
    EXPECT_THROW(delivery::Invoice("ORD-1", {}, delivery::Money(), delivery::Money(),
                                   delivery::Money()),
                 delivery::InvalidDataException);
    EXPECT_TRUE(invoice == delivery::Invoice("ORD-1", items, delivery::Money::fromRubles(24),
                                             delivery::Money::fromRubles(2),
                                             delivery::Money::fromRubles(4)));
    EXPECT_TRUE(invoice != delivery::Invoice("ORD-1", items, delivery::Money::fromRubles(24),
                                             delivery::Money::fromRubles(3),
                                             delivery::Money::fromRubles(4)));
}

TEST(RefundTest, ProcessesOnce)
{
    delivery::Refund refund("ORD-1", delivery::Money::fromRubles(10), "опоздал курьер");
    EXPECT_EQ(refund.orderNumber(), "ORD-1");
    EXPECT_EQ(refund.amount().kopecks(), 1000);
    EXPECT_EQ(refund.reason(), "опоздал курьер");
    EXPECT_FALSE(refund.isProcessed());
    EXPECT_FALSE(refund.isApproved());
    refund.approve();
    EXPECT_TRUE(refund.isProcessed());
    EXPECT_TRUE(refund.isApproved());
    EXPECT_THROW(refund.reject(), delivery::InvalidDataException);
}

TEST(RefundTest, RejectsAndValidates)
{
    delivery::Refund refund("ORD-1", delivery::Money::fromRubles(10), "плохо");
    refund.reject();
    EXPECT_TRUE(refund.isProcessed());
    EXPECT_FALSE(refund.isApproved());
    EXPECT_THROW(refund.approve(), delivery::InvalidDataException);
    EXPECT_THROW(delivery::Refund("", delivery::Money::fromRubles(1), "х"),
                 delivery::InvalidDataException);
    EXPECT_THROW(delivery::Refund("ORD-1", delivery::Money::fromRubles(1), ""),
                 delivery::InvalidDataException);
    EXPECT_THROW(delivery::Refund("ORD-1", delivery::Money(), "х"),
                 delivery::InvalidDataException);
}
