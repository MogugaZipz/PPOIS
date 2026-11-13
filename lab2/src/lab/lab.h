#ifndef LAB_H
#define LAB_H

#include <deque>
#include <string>
#include <vector>
#include "core/core.h"

class Referral;

class LabTest
{
public:
    LabTest(const std::string& code, const std::string& name, double norm_min, double norm_max);

    bool is_within_norm(double value) const;

    const std::string& get_code() const;
    double get_norm_min() const;

private:
    std::string code;
    std::string name;
    double norm_min;
    double norm_max;
};

class LabResult
{
public:
    LabResult(const LabTest& test, double value, const Date& measured_on);

    bool is_abnormal() const;
    std::string interpretation() const;

    const LabTest& get_test() const;

private:
    LabTest test;
    double value;
    Date measured_on;
};

class LabOrder
{
public:
    LabOrder(int order_id, const std::vector<LabTest>& tests);

    void mark_sample_taken();
    void add_result(const LabResult& result);
    bool is_complete() const;
    std::vector<LabResult> abnormal_results() const;

    int get_order_id() const;

private:
    int order_id;
    std::vector<LabTest> tests;
    std::vector<LabResult> results;
    bool sample_taken;
};

class Laboratory
{
public:
    explicit Laboratory(const std::vector<LabTest>& catalog);

    void add_test(const LabTest& test);
    LabOrder& accept_order(Referral& referral, const std::vector<std::string>& test_codes, const Date& date);
    const LabTest& find_test(const std::string& code) const;
    LabOrder& find_order(int order_id);
    std::vector<LabOrder*> pending_orders();

private:
    std::vector<LabTest> catalog;
    std::deque<LabOrder> orders;
};

#endif
