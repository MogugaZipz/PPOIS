#ifndef ENUMS_H
#define ENUMS_H

enum class BenefitCategory
{
    NONE,
    PENSIONER,
    DISABLED,
    VETERAN
};

enum class AllergySeverity
{
    MILD,
    SEVERE
};

enum class CabinetType
{
    CONSULTATION,
    PROCEDURE,
    LAB
};

enum class AppointmentStatus
{
    BOOKED,
    ARRIVED,
    COMPLETED,
    CANCELLED
};

enum class ReferralType
{
    SPECIALIST,
    LAB
};

enum class PaymentMethod
{
    CASH,
    CARD
};

#endif
