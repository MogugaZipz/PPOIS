#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>

class PolyclinicException : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
};

class InvalidDataException : public PolyclinicException
{
public:
    using PolyclinicException::PolyclinicException;
};

class NotFoundException : public PolyclinicException
{
public:
    using PolyclinicException::PolyclinicException;
};

class SlotAlreadyBookedException : public PolyclinicException
{
public:
    using PolyclinicException::PolyclinicException;
};

class NoFreeSlotException : public PolyclinicException
{
public:
    using PolyclinicException::PolyclinicException;
};

class AppointmentLimitExceededException : public PolyclinicException
{
public:
    using PolyclinicException::PolyclinicException;
};

class ReferralRequiredException : public PolyclinicException
{
public:
    using PolyclinicException::PolyclinicException;
};

class DocumentNotValidException : public PolyclinicException
{
public:
    using PolyclinicException::PolyclinicException;
};

class NotQualifiedException : public PolyclinicException
{
public:
    using PolyclinicException::PolyclinicException;
};

class AllergyConflictException : public PolyclinicException
{
public:
    using PolyclinicException::PolyclinicException;
};

class SickLeaveLimitExceededException : public PolyclinicException
{
public:
    using PolyclinicException::PolyclinicException;
};

class VaccinationIntervalException : public PolyclinicException
{
public:
    using PolyclinicException::PolyclinicException;
};

class InsufficientStockException : public PolyclinicException
{
public:
    using PolyclinicException::PolyclinicException;
};

class InvoiceAlreadyPaidException : public PolyclinicException
{
public:
    using PolyclinicException::PolyclinicException;
};

#endif
