#include <limits>
#include <memory>
#include <set>
#include <sstream>
#include <utility>
#include "cli/cli.h"
#include "exceptions.h"

namespace
{
enum Section
{
    SECTION_EXIT = 0,
    SECTION_SETUP,
    SECTION_STAFF,
    SECTION_RECEPTION,
    SECTION_DOCTOR,
    SECTION_LAB,
    SECTION_PROCEDURE,
    SECTION_CASHIER,
    SECTION_REPORTS
};

enum SetupItem
{
    SETUP_DISTRICT = 1,
    SETUP_CABINET,
    SETUP_DEPARTMENT,
    SETUP_LAB_TEST,
    SETUP_SERVICE,
    SETUP_DISCOUNT,
    SETUP_VACCINE,
    SETUP_STOCK_ITEM
};

enum StaffItem
{
    STAFF_DOCTOR = 1,
    STAFF_SHIFT,
    STAFF_NURSE,
    STAFF_TECHNICIAN,
    STAFF_RECEPTIONIST
};

enum ReceptionItem
{
    RECEPTION_REGISTER = 1,
    RECEPTION_ALLERGY,
    RECEPTION_BOOK,
    RECEPTION_CANCEL,
    RECEPTION_RESCHEDULE,
    RECEPTION_CHECK_IN,
    RECEPTION_CALL_NEXT
};

enum VisitItem
{
    VISIT_START = 1,
    VISIT_DIAGNOSIS,
    VISIT_PRESCRIPTION,
    VISIT_REFERRAL,
    VISIT_SICK_LEAVE,
    VISIT_EXTEND,
    VISIT_FINISH
};

enum LabItem
{
    LAB_ORDER = 1,
    LAB_SAMPLE,
    LAB_RESULT
};

enum ProcedureItem
{
    PROCEDURE_VACCINATE = 1,
    PROCEDURE_LOW_STOCK,
    PROCEDURE_RESTOCK
};

enum DoctorType
{
    DOCTOR_OTHER = 0,
    DOCTOR_THERAPIST,
    DOCTOR_PEDIATRICIAN,
    DOCTOR_TYPE_COUNT
};

const char* const MAIN_MENU =
    "\n1. Справочники\n2. Персонал\n3. Регистратура\n4. Приём врача\n5. Лаборатория\n"
    "6. Процедурный кабинет\n7. Касса\n8. Отчёты\n0. Выход\nВыбор: ";
const char* const SETUP_MENU =
    "1. Участок\n2. Кабинет\n3. Отделение\n4. Анализ\n5. Услуга\n6. Скидка по льготе\n7. Вакцина\n"
    "8. Позиция склада\nВыбор: ";
const char* const STAFF_MENU = "1. Врач\n2. Смена врача\n3. Медсестра\n4. Лаборант\n5. Регистратор\nВыбор: ";
const char* const RECEPTION_MENU =
    "1. Регистрация пациента\n2. Аллергия\n3. Записать на приём\n4. Отменить запись\n5. Перенести запись\n"
    "6. Талон и очередь\n7. Вызвать следующего\nВыбор: ";
const char* const DOCTOR_MENU =
    "1. Начать приём\n2. Диагноз\n3. Рецепт\n4. Направление\n5. Открыть больничный\n6. Продлить больничный\n"
    "7. Завершить приём\nВыбор: ";
const char* const LAB_MENU = "1. Принять заказ\n2. Взять биоматериал\n3. Внести результат\nВыбор: ";
const char* const PROCEDURE_MENU = "1. Прививка\n2. Что дозаказать\n3. Пополнить склад\nВыбор: ";
const char* const UNKNOWN_ITEM = "Нет такого пункта\n";

const char* const CLINIC_NAME = "Поликлиника";
const int YES_NO_COUNT = 2;
const int BENEFIT_COUNT = 4;
const int SEVERITY_COUNT = 2;
const int CABINET_TYPE_COUNT = 3;
const int REFERRAL_TYPE_COUNT = 2;
const int PAYMENT_METHOD_COUNT = 2;
}

Cli::Cli(std::istream& in, std::ostream& out, const Date& today):
    in(in), out(out), today(today), clinic(CLINIC_NAME), current_appointment(nullptr)
{
}

int Cli::run()
{
    int section = read_int(MAIN_MENU);
    while (section != SECTION_EXIT)
    {
        try
        {
            open_section(section);
        }
        catch (const PolyclinicException& error)
        {
            out << "Ошибка: " << error.what() << '\n';
        }
        section = read_int(MAIN_MENU);
    }
    return 0;
}

int Cli::read_int(const std::string& prompt)
{
    out << prompt;
    int value = 0;
    while (!(in >> value))
    {
        if (in.eof())
        {
            return 0;
        }
        in.clear();
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        out << "Введите целое число: ";
    }
    return value;
}

double Cli::read_double(const std::string& prompt)
{
    std::string text = read_word(prompt);
    try
    {
        return std::stod(text);
    }
    catch (const std::exception&)
    {
        throw InvalidDataException("Ожидалось число");
    }
}

std::string Cli::read_word(const std::string& prompt)
{
    out << prompt;
    std::string word;
    in >> word;
    return word;
}

std::string Cli::read_line(const std::string& prompt)
{
    out << prompt;
    std::string line;
    in >> std::ws;
    std::getline(in, line);
    return line;
}

std::vector<std::string> Cli::read_words(const std::string& prompt)
{
    std::istringstream line(read_line(prompt));
    std::vector<std::string> words;
    std::string word;
    while (line >> word)
    {
        words.push_back(word);
    }
    return words;
}

int Cli::read_choice(const std::string& prompt, int count)
{
    int choice = read_int(prompt);
    if (choice < 0 || choice >= count)
    {
        throw InvalidDataException("Нет такого варианта");
    }
    return choice;
}


Date Cli::read_date(const std::string& prompt)
{
    out << prompt;
    int day = read_int("день: ");
    int month = read_int("месяц: ");
    int year = read_int("год: ");
    return Date(day, month, year);
}

Address Cli::read_address()
{
    std::string street = read_word("Улица: ");
    std::string house = read_word("Дом: ");
    return Address(street, house);
}

Person Cli::read_person()
{
    std::string first_name = read_word("Имя: ");
    std::string last_name = read_word("Фамилия: ");
    Date birth_date = read_date("Дата рождения, ");
    Address address = read_address();
    std::string phone = read_word("Телефон (+375XXXXXXXXX): ");
    return Person(first_name, last_name, birth_date, address, ContactInfo(phone));
}

Employee Cli::read_employee()
{
    Person person = read_person();
    int employee_id = read_int("Табельный номер: ");
    Date hire_date = read_date("Дата приёма на работу, ");
    double monthly_rate = read_double("Ставка: ");
    return Employee(person, employee_id, hire_date, monthly_rate);
}

Specialization Cli::read_specialization()
{
    std::string code = read_word("Код специальности: ");
    std::string name = read_line("Название специальности: ");
    int slot_minutes = read_int("Минут на приём: ");
    bool requires_referral = read_choice("Нужно направление (0 нет, 1 да): ", YES_NO_COUNT) == 1;
    return Specialization(code, name, slot_minutes, requires_referral);
}

std::optional<InsurancePolicy> Cli::read_insurance()
{
    if (read_choice("Полис ДМС (0 нет, 1 есть): ", YES_NO_COUNT) == 0)
    {
        return std::nullopt;
    }
    std::string number = read_word("Номер полиса: ");
    std::string company_name = read_line("Страховая: ");
    Date valid_until = read_date("Действует до, ");
    double coverage_limit = read_double("Лимит: ");
    return InsurancePolicy(number, company_name, valid_until, coverage_limit);
}

Referral* Cli::read_referral(Patient& patient)
{
    if (read_choice("Есть направление (0 нет, 1 да): ", YES_NO_COUNT) == 0)
    {
        return nullptr;
    }
    return &patient.get_card().find_referral(read_int("Номер направления: "));
}


Patient& Cli::current_patient()
{
    current_visit();
    return *current_appointment->get_patient();
}

Visit& Cli::current_visit()
{
    if (!visit.has_value())
    {
        throw InvalidDataException("Приём не начат");
    }
    return *visit;
}


void Cli::open_section(int section)
{
    switch (section)
    {
    case SECTION_SETUP: setup_menu(); break;
    case SECTION_STAFF: staff_menu(); break;
    case SECTION_RECEPTION: reception_menu(); break;
    case SECTION_DOCTOR: doctor_menu(); break;
    case SECTION_LAB: lab_menu(); break;
    case SECTION_PROCEDURE: procedure_menu(); break;
    case SECTION_CASHIER: checkout(); break;
    case SECTION_REPORTS: print_reports(); break;
    default: out << UNKNOWN_ITEM;
    }
}

void Cli::setup_menu()
{
    switch (read_int(SETUP_MENU))
    {
    case SETUP_DISTRICT: add_district(); break;
    case SETUP_CABINET: add_cabinet(); break;
    case SETUP_DEPARTMENT: add_department(); break;
    case SETUP_LAB_TEST: add_lab_test(); break;
    case SETUP_SERVICE: add_service(); break;
    case SETUP_DISCOUNT: set_discount(); break;
    case SETUP_VACCINE: add_vaccine(); break;
    case SETUP_STOCK_ITEM: add_stock_item(); break;
    default: out << UNKNOWN_ITEM;
    }
}

void Cli::staff_menu()
{
    switch (read_int(STAFF_MENU))
    {
    case STAFF_DOCTOR: add_doctor(); break;
    case STAFF_SHIFT: add_shift(); break;
    case STAFF_NURSE: add_nurse(); break;
    case STAFF_TECHNICIAN: add_technician(); break;
    case STAFF_RECEPTIONIST: add_receptionist(); break;
    default: out << UNKNOWN_ITEM;
    }
}

void Cli::reception_menu()
{
    switch (read_int(RECEPTION_MENU))
    {
    case RECEPTION_REGISTER: register_patient(); break;
    case RECEPTION_ALLERGY: add_allergy(); break;
    case RECEPTION_BOOK: book_appointment(); break;
    case RECEPTION_CANCEL: cancel_appointment(); break;
    case RECEPTION_RESCHEDULE: reschedule_appointment(); break;
    case RECEPTION_CHECK_IN: check_in(); break;
    case RECEPTION_CALL_NEXT: call_next(); break;
    default: out << UNKNOWN_ITEM;
    }
}

void Cli::doctor_menu()
{
    switch (read_int(DOCTOR_MENU))
    {
    case VISIT_START: start_visit(); break;
    case VISIT_DIAGNOSIS: add_diagnosis(); break;
    case VISIT_PRESCRIPTION: prescribe(); break;
    case VISIT_REFERRAL: refer(); break;
    case VISIT_SICK_LEAVE: open_sick_leave(); break;
    case VISIT_EXTEND: extend_sick_leave(); break;
    case VISIT_FINISH: finish_visit(); break;
    default: out << UNKNOWN_ITEM;
    }
}

void Cli::lab_menu()
{
    switch (read_int(LAB_MENU))
    {
    case LAB_ORDER: accept_lab_order(); break;
    case LAB_SAMPLE: take_sample(); break;
    case LAB_RESULT: enter_lab_result(); break;
    default: out << UNKNOWN_ITEM;
    }
}

void Cli::procedure_menu()
{
    switch (read_int(PROCEDURE_MENU))
    {
    case PROCEDURE_VACCINATE: vaccinate(); break;
    case PROCEDURE_LOW_STOCK: print_low_stock(); break;
    case PROCEDURE_RESTOCK: restock(); break;
    default: out << UNKNOWN_ITEM;
    }
}

void Cli::add_district()
{
    int number = read_int("Номер участка: ");
    clinic.add_district(District(number, read_words("Улицы через пробел: ")));
    out << "Участок добавлен\n";
}

void Cli::add_cabinet()
{
    std::string number = read_word("Номер кабинета: ");
    int floor = read_int("Этаж: ");
    int type = read_choice("Тип (0 приём, 1 процедурный, 2 лаборатория): ", CABINET_TYPE_COUNT);
    clinic.add_cabinet(number, floor, static_cast<CabinetType>(type));
    out << "Кабинет добавлен\n";
}

void Cli::add_department()
{
    clinic.add_department(Department(read_line("Название отделения: "), {}));
    out << "Отделение добавлено\n";
}

void Cli::add_lab_test()
{
    std::string code = read_word("Код анализа: ");
    std::string name = read_line("Название: ");
    double norm_min = read_double("Нижняя норма: ");
    double norm_max = read_double("Верхняя норма: ");
    clinic.get_laboratory().add_test(LabTest(code, name, norm_min, norm_max));
    out << "Анализ добавлен\n";
}

void Cli::add_service()
{
    std::string code = read_word("Код услуги: ");
    std::string name = read_line("Название: ");
    double price = read_double("Цена: ");
    clinic.get_price_list().add_service(MedicalService(code, name, price));
    out << "Услуга добавлена\n";
}

void Cli::set_discount()
{
    int category = read_choice("Льгота (0 нет, 1 пенсионер, 2 инвалид, 3 ветеран): ", BENEFIT_COUNT);
    double percent = read_double("Скидка, %: ");
    clinic.get_discounts().set_discount(static_cast<BenefitCategory>(category), percent);
    out << "Скидка задана\n";
}

void Cli::add_vaccine()
{
    std::string name = read_line("Название вакцины: ");
    int doses_required = read_int("Доз в курсе: ");
    int min_interval_days = read_int("Интервал между дозами, дней: ");
    clinic.add_vaccine(Vaccine(name, doses_required, min_interval_days));
    out << "Вакцина добавлена\n";
}

void Cli::add_stock_item()
{
    std::string name = read_line("Название: ");
    int quantity = read_int("Количество: ");
    int min_quantity = read_int("Минимальный остаток: ");
    clinic.get_inventory().add_item(StockItem(name, quantity, min_quantity));
    out << "Позиция добавлена\n";
}

void Cli::add_doctor()
{
    int type = read_choice("Тип (0 врач, 1 терапевт, 2 педиатр): ", DOCTOR_TYPE_COUNT);
    Employee employee = read_employee();
    Specialization specialization = read_specialization();
    std::string department_name = read_line("Отделение: ");
    if (type == DOCTOR_THERAPIST)
    {
        out << "Адрес на участке терапевта\n";
        clinic.hire_therapist(employee, specialization, read_address(), department_name);
    }
    else if (type == DOCTOR_PEDIATRICIAN)
    {
        auto pediatrician = std::make_unique<Pediatrician>(employee, specialization, config::ADULT_AGE);
        clinic.hire_doctor(std::move(pediatrician), department_name);
    }
    else
    {
        clinic.hire_doctor(std::make_unique<Doctor>(employee, specialization), department_name);
    }
    out << "Врач добавлен\n";
}

void Cli::add_shift()
{
    Doctor& doctor = clinic.find_doctor(read_int("Табельный номер врача: "));
    Date date = read_date("Дата смены, ");
    int start_minute = read_int("Начало, час: ") * config::MINUTES_IN_HOUR;
    int end_minute = read_int("Конец, час: ") * config::MINUTES_IN_HOUR;
    Cabinet& cabinet = clinic.find_cabinet(read_word("Номер кабинета: "));
    WorkShift shift(date, TimeInterval(start_minute, end_minute), &cabinet);
    doctor.get_schedule().add_shift(shift, doctor.get_specialization());
    out << "Смена добавлена\n";
}

void Cli::add_nurse()
{
    Employee employee = read_employee();
    Cabinet& cabinet = clinic.find_cabinet(read_word("Номер кабинета: "));
    bool certified = read_choice("Допуск к прививкам (0 нет, 1 да): ", YES_NO_COUNT) == 1;
    clinic.hire_nurse(Nurse(employee, &cabinet, certified));
    out << "Медсестра добавлена\n";
}

void Cli::add_technician()
{
    Employee employee = read_employee();
    std::vector<std::string> codes = read_words("Допуски (коды анализов через пробел): ");
    clinic.hire_technician(LabTechnician(employee, std::set<std::string>(codes.begin(), codes.end())));
    out << "Лаборант добавлен\n";
}

void Cli::add_receptionist()
{
    Employee employee = read_employee();
    clinic.hire_receptionist(Receptionist(employee, read_int("Номер окна: ")));
    out << "Регистратор добавлен\n";
}

void Cli::register_patient()
{
    Person person = read_person();
    int category = read_choice("Льгота (0 нет, 1 пенсионер, 2 инвалид, 3 ветеран): ", BENEFIT_COUNT);
    std::optional<InsurancePolicy> insurance = read_insurance();
    Patient& patient = clinic.register_patient(person, static_cast<BenefitCategory>(category), insurance);
    Therapist* district_therapist = clinic.therapist_for(patient);
    std::string therapist_name = district_therapist == nullptr ? "не назначен" : district_therapist->full_name();
    out << "Пациент №" << patient.get_patient_id() << ", участковый терапевт: " << therapist_name << '\n';
}

void Cli::add_allergy()
{
    Patient& patient = clinic.find_patient(read_int("Номер пациента: "));
    std::string substance = read_word("Вещество: ");
    int severity = read_choice("Тяжесть (0 лёгкая, 1 тяжёлая): ", SEVERITY_COUNT);
    patient.add_allergy(Allergy(substance, static_cast<AllergySeverity>(severity)));
    out << "Аллергия добавлена\n";
}

void Cli::book_appointment()
{
    Patient& patient = clinic.find_patient(read_int("Номер пациента: "));
    Doctor& doctor = clinic.find_doctor(read_int("Табельный номер врача: "));
    Referral* referral = read_referral(patient);
    Appointment& appointment = clinic.get_booking().book(patient, doctor, today, referral);
    out << "Запись №" << appointment.get_appointment_id() << '\n';
}

void Cli::cancel_appointment()
{
    clinic.get_booking().cancel(read_int("Номер записи: "));
    out << "Запись отменена\n";
}

void Cli::reschedule_appointment()
{
    Appointment& appointment = clinic.get_booking().reschedule(read_int("Номер записи: "), today);
    out << "Новая запись №" << appointment.get_appointment_id() << '\n';
}

void Cli::check_in()
{
    int appointment_id = read_int("Номер записи: ");
    int receptionist_id = read_int("Табельный номер регистратора: ");
    std::string cabinet_number = read_word("Номер кабинета: ");
    Ticket ticket = clinic.check_in(appointment_id, receptionist_id, cabinet_number);
    int position = clinic.queue_of(cabinet_number).position_of(ticket.get_number());
    out << "Талон " << ticket.get_number() << ", место в очереди: " << position << '\n';
}

void Cli::call_next()
{
    ElectronicQueue& queue = clinic.queue_of(read_word("Номер кабинета: "));
    out << "Приглашается талон " << queue.call_next().get_number() << '\n';
}

void Cli::start_visit()
{
    Appointment& appointment = clinic.get_booking().find_by_id(read_int("Номер записи: "));
    std::string complaints = read_line("Жалобы: ");
    double temperature = read_double("Температура: ");
    int systolic = read_int("Давление верхнее: ");
    int diastolic = read_int("Давление нижнее: ");
    int pulse = read_int("Пульс: ");
    VitalSigns vitals(temperature, systolic, diastolic, pulse);
    visit = appointment.get_doctor()->start_visit(appointment, complaints, vitals);
    current_appointment = &appointment;
    std::string fever = vitals.has_fever() ? ", лихорадка" : "";
    std::string hypertension = vitals.is_hypertensive() ? ", гипертония" : "";
    out << "Приём начат" << fever << hypertension << '\n';
}

void Cli::add_diagnosis()
{
    Visit& current = current_visit();
    std::string code = read_word("Код МКБ-10: ");
    std::string description = read_line("Описание: ");
    bool chronic = read_choice("Хроническое (0 нет, 1 да): ", YES_NO_COUNT) == 1;
    current.add_diagnosis(Diagnosis(Icd10Code(code), description, chronic));
    out << "Диагноз добавлен\n";
}

void Cli::prescribe()
{
    Patient& patient = current_patient();
    std::string name = read_line("Препарат: ");
    std::string substance = read_word("Действующее вещество: ");
    bool prescription_only = read_choice("Рецептурный (0 нет, 1 да): ", YES_NO_COUNT) == 1;
    current_appointment->get_doctor()->prescribe(patient, Medication(name, substance, prescription_only), today);
    out << "Рецепт выписан\n";
}

void Cli::refer()
{
    Patient& patient = current_patient();
    int type = read_choice("Куда (0 к специалисту, 1 в лабораторию): ", REFERRAL_TYPE_COUNT);
    std::string target = read_word("Код специальности или анализа: ");
    Doctor* doctor = current_appointment->get_doctor();
    Referral referral = doctor->refer(patient, static_cast<ReferralType>(type), target, today);
    out << "Направление №" << referral.get_referral_id() << '\n';
}

void Cli::open_sick_leave()
{
    Patient& patient = current_patient();
    Icd10Code code(read_word("Код МКБ-10: "));
    std::string description = read_line("Описание: ");
    int days = read_int("Дней: ");
    Doctor* doctor = current_appointment->get_doctor();
    SickLeave sick_leave = doctor->open_sick_leave(patient, Diagnosis(code, description, false), today, days);
    out << "Больничный " << sick_leave.get_number() << '\n';
}

void Cli::extend_sick_leave()
{
    Patient& patient = clinic.find_patient(read_int("Номер пациента: "));
    SickLeave& sick_leave = patient.get_card().find_sick_leave(read_word("Номер больничного: "));
    int extra_days = read_int("Продлить на дней: ");
    bool commission_approved = read_choice("Решение комиссии (0 нет, 1 есть): ", YES_NO_COUNT) == 1;
    sick_leave.extend(extra_days, commission_approved);
    out << "Больничный продлён\n";
}

void Cli::finish_visit()
{
    Visit& current = current_visit();
    MedicalCard& card = current_patient().get_card();
    int doctor_id = current_appointment->get_doctor()->get_employee_id();
    current.finish(card, today, doctor_id);
    visit.reset();
    current_appointment = nullptr;
    out << "Приём завершён\n";
}

void Cli::accept_lab_order()
{
    Patient& patient = clinic.find_patient(read_int("Номер пациента: "));
    Referral& referral = patient.get_card().find_referral(read_int("Номер направления: "));
    std::vector<std::string> codes = read_words("Коды анализов через пробел: ");
    LabOrder& order = clinic.get_laboratory().accept_order(referral, codes, today);
    out << "Заказ №" << order.get_order_id() << '\n';
}

void Cli::take_sample()
{
    LabOrder& order = clinic.get_laboratory().find_order(read_int("Номер заказа: "));
    clinic.find_nurse(read_int("Табельный номер медсестры: ")).take_sample(order);
    out << "Биоматериал взят\n";
}

void Cli::enter_lab_result()
{
    LabOrder& order = clinic.get_laboratory().find_order(read_int("Номер заказа: "));
    LabTechnician& technician = clinic.find_technician(read_int("Табельный номер лаборанта: "));
    const LabTest& test = clinic.get_laboratory().find_test(read_word("Код анализа: "));
    LabResult result = technician.measure(test, read_double("Значение: "), today);
    order.add_result(result);
    out << "Результат: " << result.interpretation() << '\n';
    if (order.is_complete())
    {
        out << "Заказ выполнен, отклонений: " << order.abnormal_results().size() << '\n';
    }
}

void Cli::vaccinate()
{
    Nurse& nurse = clinic.find_nurse(read_int("Табельный номер медсестры: "));
    Patient& patient = clinic.find_patient(read_int("Номер пациента: "));
    const Vaccine& vaccine = clinic.find_vaccine(read_line("Вакцина: "));
    VaccinationRecord record = nurse.vaccinate(patient, vaccine, clinic.get_inventory(), today);
    std::string course = record.completes_course() ? ", курс завершён" : "";
    out << "Сделана доза " << record.get_dose_number() << course << '\n';
}

void Cli::print_low_stock()
{
    for (const StockItem& item : clinic.get_inventory().low_stock())
    {
        out << "Дозаказать: " << item.get_name() << '\n';
    }
}

void Cli::restock()
{
    std::string name = read_line("Название: ");
    clinic.get_inventory().restock(name, read_int("Количество: "));
    out << "Склад пополнен\n";
}

void Cli::checkout()
{
    Invoice invoice = clinic.create_invoice(read_int("Номер пациента: "));
    for (const std::string& code : read_words("Коды услуг через пробел: "))
    {
        invoice.add_service(clinic.get_price_list().find(code));
    }
    out << "К оплате: " << invoice.total(clinic.get_discounts(), today) << '\n';
    double amount = read_double("Внесено: ");
    int method = read_choice("Способ (0 наличные, 1 карта): ", PAYMENT_METHOD_COUNT);
    Payment payment = clinic.pay(invoice, amount, static_cast<PaymentMethod>(method), today);
    out << "Сдача: " << payment.change() << '\n';
}

void Cli::print_reports()
{
    ReportGenerator report(clinic);
    for (const auto& [doctor_id, load] : report.doctor_workload(today))
    {
        out << "Загрузка врача " << doctor_id << ": " << load * config::PERCENT_BASE << "%\n";
    }
    for (const auto& [code, count] : report.diagnosis_frequency())
    {
        out << "Диагноз " << code << ": " << count << '\n';
    }
    out << "Выручка: " << report.revenue() << '\n';
}
