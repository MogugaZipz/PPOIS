#ifndef PHARMACY_H
#define PHARMACY_H

#include <map>
#include <string>
#include <vector>
#include "core/core.h"

class Vaccine
{
public:
    Vaccine(const std::string& name, int doses_required, int min_interval_days);

    bool is_interval_satisfied(const Date& last_dose, const Date& date) const;

    const std::string& get_name() const;
    int get_doses_required() const;

private:
    std::string name;
    int doses_required;
    int min_interval_days;
};

class VaccinationRecord
{
public:
    VaccinationRecord(const Vaccine& vaccine, const Date& date, int dose_number);

    bool completes_course() const;

    const Vaccine& get_vaccine() const;
    const Date& get_date() const;
    int get_dose_number() const;

private:
    Vaccine vaccine;
    Date date;
    int dose_number;
};

class StockItem
{
public:
    StockItem(const std::string& name, int quantity, int min_quantity);

    void add(int amount);
    void take(int amount);
    bool needs_restock() const;

    const std::string& get_name() const;

private:
    std::string name;
    int quantity;
    int min_quantity;
};

class Inventory
{
public:
    void add_item(const StockItem& item);
    void restock(const std::string& name, int amount);
    void consume(const std::string& name, int amount);
    std::vector<StockItem> low_stock() const;

private:
    std::map<std::string, StockItem> items;

    StockItem& find_item(const std::string& name);
};

#endif
