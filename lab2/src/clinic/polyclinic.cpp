#include <string>
#include <utility>
#include "clinic/clinic.h"
#include "exceptions.h"

Polyclinic::Polyclinic(const std::string& name):
    name(name), next_invoice_id(1), laboratory({}), price_list({}), discounts({})
{
}

Patient& Polyclinic::register_patient(const Person& person, BenefitCategory category,
                                      const std::optional<InsurancePolicy>& insurance)
{
    district_for(person.get_address());
    int patient_id = static_cast<int>(patients.size()) + 1;
    patients.emplace_back(person, patient_id, category, insurance);
    return patients.back();
}

District& Polyclinic::add_district(const District& district)
{
    districts.push_back(district);
    return districts.back();
}

Department& Polyclinic::add_department(const Department& department)
{
    departments.push_back(department);
    return departments.back();
}

District& Polyclinic::district_for(const Address& address)
{
    for (District& district : districts)
    {
        if (district.serves(address))
        {
            return district;
        }
    }
    throw NotFoundException("Адрес не входит ни в один участок");
}

Therapist* Polyclinic::therapist_for(const Patient& patient)
{
    return district_for(patient.get_address()).get_therapist();
}

Patient& Polyclinic::find_patient(int patient_id)
{
    for (Patient& patient : patients)
    {
        if (patient.get_patient_id() == patient_id)
        {
            return patient;
        }
    }
    throw NotFoundException("Пациент не найден: " + std::to_string(patient_id));
}

Doctor& Polyclinic::find_doctor(int employee_id)
{
    auto found = doctors.find(employee_id);
    if (found == doctors.end())
    {
        throw NotFoundException("Врач не найден: " + std::to_string(employee_id));
    }
    return *found->second;
}

Cabinet& Polyclinic::add_cabinet(const std::string& number, int floor, CabinetType type)
{
    auto [position, added] = cabinets.emplace(number, Cabinet(number, floor, type));
    if (!added)
    {
        throw InvalidDataException("Кабинет уже есть: " + number);
    }
    queues.emplace(number, ElectronicQueue(&position->second));
    return position->second;
}

Cabinet& Polyclinic::find_cabinet(const std::string& number)
{
    auto found = cabinets.find(number);
    if (found == cabinets.end())
    {
        throw NotFoundException("Кабинет не найден: " + number);
    }
    return found->second;
}

ElectronicQueue& Polyclinic::queue_of(const std::string& cabinet_number)
{
    auto found = queues.find(cabinet_number);
    if (found == queues.end())
    {
        throw NotFoundException("Кабинет не найден: " + cabinet_number);
    }
    return found->second;
}

Doctor& Polyclinic::hire_doctor(std::unique_ptr<Doctor> doctor, const std::string& department_name)
{
    Department& department = find_department(department_name);
    int employee_id = doctor->get_employee_id();
    auto [position, added] = doctors.emplace(employee_id, std::move(doctor));
    if (!added)
    {
        throw InvalidDataException("Табельный номер уже занят: " + std::to_string(employee_id));
    }
    department.add_doctor(*position->second);
    return *position->second;
}

Therapist& Polyclinic::hire_therapist(const Employee& employee, const Specialization& specialization,
                                      const Address& district_address, const std::string& department_name)
{
    District& district = district_for(district_address);
    auto therapist = std::make_unique<Therapist>(employee, specialization, &district);
    Therapist& hired = *therapist;
    hire_doctor(std::move(therapist), department_name);
    district.assign_therapist(hired);
    return hired;
}

void Polyclinic::hire_nurse(const Nurse& nurse)
{
    if (!nurses.emplace(nurse.get_employee_id(), nurse).second)
    {
        throw InvalidDataException("Табельный номер уже занят");
    }
}

void Polyclinic::hire_technician(const LabTechnician& technician)
{
    if (!technicians.emplace(technician.get_employee_id(), technician).second)
    {
        throw InvalidDataException("Табельный номер уже занят");
    }
}

void Polyclinic::hire_receptionist(const Receptionist& receptionist)
{
    if (!receptionists.emplace(receptionist.get_employee_id(), receptionist).second)
    {
        throw InvalidDataException("Табельный номер уже занят");
    }
}

Nurse& Polyclinic::find_nurse(int employee_id)
{
    auto found = nurses.find(employee_id);
    if (found == nurses.end())
    {
        throw NotFoundException("Медсестра не найдена: " + std::to_string(employee_id));
    }
    return found->second;
}

LabTechnician& Polyclinic::find_technician(int employee_id)
{
    auto found = technicians.find(employee_id);
    if (found == technicians.end())
    {
        throw NotFoundException("Лаборант не найден: " + std::to_string(employee_id));
    }
    return found->second;
}

Receptionist& Polyclinic::find_receptionist(int employee_id)
{
    auto found = receptionists.find(employee_id);
    if (found == receptionists.end())
    {
        throw NotFoundException("Регистратор не найден: " + std::to_string(employee_id));
    }
    return found->second;
}

void Polyclinic::add_vaccine(const Vaccine& vaccine)
{
    if (!vaccines.emplace(vaccine.get_name(), vaccine).second)
    {
        throw InvalidDataException("Вакцина уже есть: " + vaccine.get_name());
    }
}

const Vaccine& Polyclinic::find_vaccine(const std::string& name) const
{
    auto found = vaccines.find(name);
    if (found == vaccines.end())
    {
        throw NotFoundException("Вакцина не найдена: " + name);
    }
    return found->second;
}

Ticket Polyclinic::check_in(int appointment_id, int receptionist_id, const std::string& cabinet_number)
{
    Appointment& appointment = booking.find_by_id(appointment_id);
    Receptionist& receptionist = find_receptionist(receptionist_id);
    ElectronicQueue& queue = queue_of(cabinet_number);
    appointment.mark_arrived();
    Ticket ticket = receptionist.issue_ticket(appointment);
    queue.check_in(ticket);
    return ticket;
}

Invoice Polyclinic::create_invoice(int patient_id)
{
    Patient& patient = find_patient(patient_id);
    return Invoice(next_invoice_id++, &patient);
}

Payment Polyclinic::pay(Invoice& invoice, double amount, PaymentMethod method, const Date& date)
{
    Payment payment = Payment::process(invoice, amount, method, discounts, date);
    payments.push_back(payment);
    return payment;
}

BookingService& Polyclinic::get_booking()
{
    return booking;
}

Laboratory& Polyclinic::get_laboratory()
{
    return laboratory;
}

Inventory& Polyclinic::get_inventory()
{
    return inventory;
}

PriceList& Polyclinic::get_price_list()
{
    return price_list;
}

DiscountPolicy& Polyclinic::get_discounts()
{
    return discounts;
}

Department& Polyclinic::find_department(const std::string& name)
{
    for (Department& department : departments)
    {
        if (department.get_name() == name)
        {
            return department;
        }
    }
    throw NotFoundException("Отделение не найдено: " + name);
}

const std::deque<Department>& Polyclinic::get_departments() const
{
    return departments;
}

const std::deque<Patient>& Polyclinic::get_patients() const
{
    return patients;
}

const std::vector<Payment>& Polyclinic::get_payments() const
{
    return payments;
}
