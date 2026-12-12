#include <sstream>
#include <string>
#include "catch.hpp"
#include "cli/cli.h"

namespace
{
const std::string EMPLOYEE_DATA = " 1 1 1980 Сурганова 1 +375291112233 ";
const std::string HIRE_DATA = " 1 9 2010 2000\n";

int next_document_id()
{
    Person person("Тест", "Тестов", Date(1, 1, 1990), Address("Сурганова", "1"), ContactInfo("+375291112233"));
    Patient patient(person, 1);
    Doctor doctor(Employee(person, 1, Date(1, 1, 2020), 1.0), Specialization("THER", "Терапевт", 20, false));
    return doctor.refer(patient, ReferralType::LAB, "GLU", Date(1, 1, 2026)).get_referral_id() + 1;
}

std::string setup_session()
{
    return "1 1 1\nСурганова Козлова\n1 2 101 1 0\n1 2 105 1 1\n1 2 106 1 5\n1 2 101 1 0\n"
           "1 3\nТерапевтическое\n1 4 GLU\nГлюкоза\n3.3 5.5\n1 4 CHOL\nХолестерин\n3.0 5.2\n"
           "1 5 US\nУЗИ\n60\n1 6 1 20\n1 7\nГрипп\n1 0\n1 8\nГрипп\n1 3\n1 9\n";
}

std::string staff_session()
{
    return "2 1 1 Ольга Смирнова" + EMPLOYEE_DATA + "1" + HIRE_DATA
           + "THER\nТерапевт\n20 0\nТерапевтическое\nСурганова 1\n"
           "2 1 0 Павел Орлов" + EMPLOYEE_DATA + "3" + HIRE_DATA + "CARDIO\nКардиолог\n30 1\nТерапевтическое\n"
           "2 1 2 Ирина Козлова" + EMPLOYEE_DATA + "2" + HIRE_DATA + "PED\nПедиатр\n20 0\nТерапевтическое\n"
           "2 2 1 10 11 2026 8 12 101\n2 2 3 10 11 2026 8 12 101\n"
           "2 3 Елена Белова" + EMPLOYEE_DATA + "4" + HIRE_DATA + "105 1\n"
           "2 4 Олег Новиков" + EMPLOYEE_DATA + "5" + HIRE_DATA + "GLU\n"
           "2 5 Анна Ли" + EMPLOYEE_DATA + "6" + HIRE_DATA + "1\n2 9\n";
}

std::string visit_session(int first_document_id)
{
    std::string cardio_referral = std::to_string(first_document_id + 1);
    std::string lab_referral = std::to_string(first_document_id + 2);
    std::string sick_leave = "Б-" + std::to_string(first_document_id + 3);
    return "3 1 Иван Петров 5 3 1955 Сурганова 7 +375291234567 1 1 ДМС-1\nБелгосстрах\n31 12 2026 30\n"
           "3 1 Олег Ким 1 2 1990 Ленина 3 +375291234567 0 0\n3 2 1 ибупрофен 1\n3 3 1 1 0\n3 3 1 3 0\n"
           "3 6 1 7 101\n3 6 1 6 101\n3 7 101\n3 9\n4 2\n4 1 1\nКашель\n38.1 150 95 80\n4 2 J06.9\nОРВИ\n0\n"
           "4 3\nНурофен\nибупрофен 0\n4 3\nАмоксиклав\nамоксициллин 1\n4 4 0 CARDIO\n4 4 1 LAB\n"
           "4 5 J06.9\nОРВИ\n5\n4 6 1 " + sick_leave + " 10 0\n4 7\n4 9\n"
           "3 3 1 3 1 " + cardio_referral + "\n3 5 2\n3 4 3\n"
           "5 1 1 " + lab_referral + "\nGLU CHOL\n";
}

std::string service_session()
{
    return "5 3 1 5 GLU 7\n5 2 1 4\n5 3 1 5 GLU 7\n5 3 1 5 CHOL 4\n5 9\n"
           "6 1 4 1\nГрипп\n6 2\n6 3\nГрипп\n5\n6 9\n7 1\nUS\nabc\n7 1\nUS\n20 0\n8\n9\nx\n0\n";
}

bool contains(const std::string& text, const std::string& part)
{
    return text.find(part) != std::string::npos;
}
}

TEST_CASE("Cli")
{
    int first_document_id = next_document_id();
    std::istringstream input(setup_session() + staff_session() + visit_session(first_document_id) + service_session());
    std::ostringstream output;
    Cli cli(input, output, Date(10, 11, 2026));
    REQUIRE(cli.run() == 0);

    std::string text = output.str();
    REQUIRE(contains(text, "Ошибка: Нет такого варианта"));
    REQUIRE(contains(text, "Ошибка: Кабинет уже есть: 101"));
    REQUIRE(contains(text, "Пациент №1, участковый терапевт: Смирнова Ольга"));
    REQUIRE(contains(text, "Ошибка: Адрес не входит ни в один участок"));
    REQUIRE(contains(text, "Ошибка: К этому специалисту нужно действующее направление"));
    REQUIRE(contains(text, "Ошибка: Регистратор не найден: 7"));
    REQUIRE(contains(text, "Талон 1-1, место в очереди: 1"));
    REQUIRE(contains(text, "Приглашается талон 1-1"));
    REQUIRE(contains(text, "Ошибка: Приём не начат"));
    REQUIRE(contains(text, "Приём начат, лихорадка, гипертония"));
    REQUIRE(contains(text, "Ошибка: У пациента аллергия на этот препарат"));
    REQUIRE(contains(text, "Направление №" + std::to_string(first_document_id + 2)));
    REQUIRE(contains(text, "Ошибка: Продление сверх лимита только по решению комиссии"));
    REQUIRE(contains(text, "Приём завершён"));
    REQUIRE(contains(text, "Новая запись №3"));
    REQUIRE(contains(text, "Запись отменена"));
    REQUIRE(contains(text, "Заказ №1"));
    REQUIRE(contains(text, "Ошибка: Биоматериал ещё не взят"));
    REQUIRE(contains(text, "Результат: повышен"));
    REQUIRE(contains(text, "Ошибка: Нет допуска к анализу CHOL"));
    REQUIRE(contains(text, "Сделана доза 1, курс завершён"));
    REQUIRE(contains(text, "Дозаказать: Грипп"));
    REQUIRE(contains(text, "Ошибка: Ожидалось число"));
    REQUIRE(contains(text, "К оплате: 18"));
    REQUIRE(contains(text, "Сдача: 2"));
    REQUIRE(contains(text, "Диагноз J06.9: 1"));
    REQUIRE(contains(text, "Выручка: 18"));
    REQUIRE(contains(text, "Введите целое число"));
    REQUIRE(contains(text, "Нет такого пункта"));
}
