#ifndef BILLING_H
#define BILLING_H

#include <map>
#include <string>
#include <vector>
#include "core/core.h"
#include "enums.h"

class Patient;

class MedicalService
{
public:
    MedicalService(const std::string& code, const std::string& name, double price);

    const std::string& get_code() const;
    double get_price() const;

private:
    std::string code;
    std::string name;
    double price;
};

class PriceList
{
public:
    explicit PriceList(const std::vector<MedicalService>& services);

    void add_service(const MedicalService& service);
    const MedicalService& find(const std::string& code) const;

private:
    std::vector<MedicalService> services;
};

class DiscountPolicy
{
public:
    explicit DiscountPolicy(const std::map<BenefitCategory, double>& percent_by_category);

    void set_discount(BenefitCategory category, double percent);
    double discount_for(const Patient& patient) const;
    double apply(double price, const Patient& patient) const;

private:
    std::map<BenefitCategory, double> percent_by_category;
};

class Invoice
{
public:
    Invoice(int invoice_id, Patient* patient);

    void add_service(const MedicalService& service);
    double total(const DiscountPolicy& policy, const Date& date) const;
    void close(const DiscountPolicy& policy, const Date& date);

    int get_invoice_id() const;

private:
    int invoice_id;
    Patient* patient;
    std::vector<MedicalService> services;
    bool paid;

    double discounted_sum(const DiscountPolicy& policy) const;
};

class Payment
{
public:
    static Payment process(Invoice& invoice, double amount, PaymentMethod method, const DiscountPolicy& policy,
                           const Date& date);
    double change() const;

    double get_due() const;

private:
    Payment(int invoice_id, double amount, double due, PaymentMethod method);

    int invoice_id;
    double amount;
    double due;
    PaymentMethod method;
};

#endif
