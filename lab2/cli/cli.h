#ifndef CLI_H
#define CLI_H

#include <iostream>
#include <optional>
#include <string>
#include <vector>
#include "clinic/clinic.h"

class Cli
{
public:
    Cli(std::istream& in, std::ostream& out, const Date& today);

    int run();

private:
    std::istream& in;
    std::ostream& out;
    Date today;
    Polyclinic clinic;
    Appointment* current_appointment;
    std::optional<Visit> visit;

    int read_int(const std::string& prompt);
    double read_double(const std::string& prompt);
    std::string read_word(const std::string& prompt);
    std::string read_line(const std::string& prompt);
    std::vector<std::string> read_words(const std::string& prompt);
    int read_choice(const std::string& prompt, int count);
    Date read_date(const std::string& prompt);
    Address read_address();
    Person read_person();
    Employee read_employee();
    Specialization read_specialization();
    std::optional<InsurancePolicy> read_insurance();
    Referral* read_referral(Patient& patient);
    Patient& current_patient();
    Visit& current_visit();

    void open_section(int section);
    void setup_menu();
    void staff_menu();
    void reception_menu();
    void doctor_menu();
    void lab_menu();
    void procedure_menu();

    void add_district();
    void add_cabinet();
    void add_department();
    void add_lab_test();
    void add_service();
    void set_discount();
    void add_vaccine();
    void add_stock_item();
    void add_doctor();
    void add_shift();
    void add_nurse();
    void add_technician();
    void add_receptionist();
    void register_patient();
    void add_allergy();
    void book_appointment();
    void cancel_appointment();
    void reschedule_appointment();
    void check_in();
    void call_next();
    void start_visit();
    void add_diagnosis();
    void prescribe();
    void refer();
    void open_sick_leave();
    void extend_sick_leave();
    void finish_visit();
    void accept_lab_order();
    void take_sample();
    void enter_lab_result();
    void vaccinate();
    void print_low_stock();
    void restock();
    void checkout();
    void print_reports();
};

#endif
