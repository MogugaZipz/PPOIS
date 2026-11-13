cmake_minimum_required(VERSION 3.10)
project(Lab2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR}/src)

add_library(polyclinic STATIC
    src/core/date.cpp
    src/core/time_interval.cpp
    src/core/address.cpp
    src/core/contact_info.cpp
    src/core/person.cpp
    src/treatment/icd10_code.cpp
    src/treatment/diagnosis.cpp
    src/treatment/vital_signs.cpp
    src/treatment/medication.cpp
    src/treatment/prescription.cpp
    src/treatment/referral.cpp
    src/treatment/sick_leave.cpp
    src/treatment/visit.cpp
    src/pharmacy/vaccine.cpp
    src/pharmacy/vaccination_record.cpp
    src/pharmacy/stock_item.cpp
    src/pharmacy/inventory.cpp
    src/scheduling/cabinet.cpp
    src/scheduling/work_shift.cpp
    src/scheduling/time_slot.cpp
    src/scheduling/schedule.cpp
    src/scheduling/appointment.cpp
    src/scheduling/booking_service.cpp
    src/scheduling/ticket.cpp
    src/scheduling/electronic_queue.cpp
    src/patients/medical_record.cpp
    src/patients/medical_card.cpp
    src/patients/allergy.cpp
    src/patients/insurance_policy.cpp
    src/patients/patient.cpp
    src/patients/district.cpp
    src/staff/specialization.cpp
    src/staff/employee.cpp
    src/staff/doctor.cpp
    src/staff/therapist.cpp
    src/staff/pediatrician.cpp
    src/staff/nurse.cpp
    src/staff/receptionist.cpp
    src/staff/lab_technician.cpp
    src/staff/department.cpp
    src/lab/lab_test.cpp
    src/lab/lab_result.cpp
    src/lab/lab_order.cpp
    src/lab/laboratory.cpp
    src/billing/medical_service.cpp
    src/billing/price_list.cpp
    src/billing/discount_policy.cpp
    src/billing/invoice.cpp
    src/billing/payment.cpp
    src/clinic/polyclinic.cpp
    src/clinic/report_generator.cpp
)
target_compile_options(polyclinic PRIVATE -Wall -Wextra)

add_library(polyclinic_cli STATIC cli/cli.cpp)
target_include_directories(polyclinic_cli PUBLIC ${CMAKE_SOURCE_DIR})
target_link_libraries(polyclinic_cli polyclinic)
target_compile_options(polyclinic_cli PRIVATE -Wall -Wextra)

add_executable(polyclinic_app main.cpp)
target_link_libraries(polyclinic_app polyclinic_cli)
target_compile_options(polyclinic_app PRIVATE -Wall -Wextra)

enable_testing()
add_executable(unit_tests
    tests/test_main.cpp
    tests/test_core.cpp
    tests/test_treatment.cpp
    tests/test_pharmacy.cpp
    tests/test_scheduling.cpp
    tests/test_patients.cpp
    tests/test_staff.cpp
    tests/test_lab.cpp
    tests/test_billing.cpp
    tests/test_clinic.cpp
    tests/test_cli.cpp
)
target_include_directories(unit_tests PRIVATE tests)
target_link_libraries(unit_tests polyclinic_cli)
add_test(NAME unit_tests COMMAND unit_tests)
