# Лабораторная работа №2. Информационная система поликлиники

Консольное приложение на C++ для городской поликлиники. Регистратура записывает пациентов к врачам, врачи ведут
приём и оформляют документы, лаборатория и процедурный кабинет выполняют назначения, касса принимает оплату
платных услуг, главврач смотрит отчёты. Данные хранятся в памяти; при запуске CLI заполняет поликлинику демо-данными.

## Кто пользуется системой

| Роль | Что делает |
|---|---|
| Регистратор | регистрирует пациентов, записывает на приём, отменяет и переносит записи, выдаёт талоны |
| Врач | ведёт приём: осмотр, диагноз, рецепт, направление, больничный |
| Медсестра | делает прививки, берёт биоматериал |
| Лаборант | вносит результаты анализов |
| Кассир | выставляет счёт и принимает оплату |
| Главврач | смотрит отчёты |

## Сценарии и бизнес-правила

1. **Регистрация пациента.** Проверяются данные (дата существует, телефон `+375XXXXXXXXX`), создаётся медкарта,
   по улице находится участок и участковый терапевт.
2. **Запись на приём.** Ищется ближайший свободный слот у выбранного врача. К специалисту, которому нужно
   направление, — только с действующим направлением. Педиатр принимает детей, терапевт — взрослых. Не больше
   `MAX_ACTIVE_APPOINTMENTS` активных записей. Отмена освобождает слот. По записи выдаётся талон.
3. **Очередь.** Пациент с талоном отмечается и встаёт в очередь кабинета, врач вызывает следующего.
4. **Приём.** Только у отмеченного пациента. Жалобы, показатели (лихорадка, гипертония), диагноз по МКБ-10.
   Без диагноза приём не завершить; при завершении в медкарту ложится запись.
5. **Назначения.** Рецепт нельзя выписать при аллергии на действующее вещество; рецепт и направление действуют
   ограниченный срок и используются один раз. Больничный врач даёт до `SICK_LEAVE_DOCTOR_LIMIT_DAYS` дней,
   дальше — только с решением комиссии.
6. **Лаборатория.** Заказ по направлению, забор биоматериала, результат вносит лаборант с допуском,
   значение сравнивается с нормой.
7. **Прививки и склад.** Прививку делает медсестра с допуском, между дозами выдерживается интервал,
   вакцина списывается со склада. Склад показывает, что пора дозаказать.
8. **Платные услуги.** Счёт из услуг прейскуранта, скидка по льготе (не больше `MAX_DISCOUNT_PERCENT`),
   остаток может оплатить полис ДМС в пределах лимита. Оплаченный счёт повторно не оплачивается.
9. **Отчёты.** Загрузка врачей за день, частота диагнозов, выручка.

## Константы (`config.h`)

| Константа | Значение |
|---|---|
| `ADULT_AGE` | 18 |
| `MAX_ACTIVE_APPOINTMENTS` | 3 |
| `DOCUMENT_VALID_DAYS` (рецепт, направление) | 30 |
| `SICK_LEAVE_DOCTOR_LIMIT_DAYS` | 10 |
| `FEVER_THRESHOLD_C` | 37.0 |
| `HYPERTENSION_SYSTOLIC` / `HYPERTENSION_DIASTOLIC` | 140 / 90 |
| `SENIORITY_BONUS_PERCENT_PER_YEAR` / `MAX_SENIORITY_BONUS_PERCENT` | 1 / 20 |
| `MAX_DISCOUNT_PERCENT` | 50 |

Значения учебные, не нормативные.

## CLI-меню

Меню повторяет сценарии; все данные (участки, кабинеты, врачи, анализы, услуги, вакцины) вводятся через него.

```
1. Справочники   — участок, кабинет, отделение, анализ, услуга, скидка, вакцина, позиция склада
2. Персонал      — врач (терапевт / педиатр / другой) со сменой, медсестра, лаборант, регистратор
3. Регистратура  — регистрация, аллергия, запись, отмена, перенос, талон и очередь, вызов следующего
4. Приём врача   — начать, диагноз, рецепт, направление, больничный, продление, завершить
5. Лаборатория   — принять заказ, забор, результат
6. Процедурный   — прививка, что дозаказать, пополнить склад
7. Касса         — счёт и оплата
8. Отчёты
0. Выход
```

CLI отделён от модели (`cli/`): он только читает ввод, вызывает публичные методы и печатает результат. Все данные
хранит `Polyclinic` (персонал, кабинеты, вакцины) и медкарта пациента (направления, больничные). Сотрудники ищутся по
табельному номеру, кабинеты — по номеру, отделения и вакцины — по названию. В CLI остаётся только открытый сейчас
приём. Ошибки модели выводятся сообщением, меню продолжает работу.

## Сборка, тесты и CI

```
cmake -S . -B build && cmake --build build
./build/polyclinic_app
ctest --test-dir build --output-on-failure
```

Тесты — Catch2 (`tests/catch.hpp`), по одному `TEST_CASE` на класс плюс сценарий меню в `test_cli.cpp`.
CI — `.github/workflows/lab2.yml` в корне репозитория:

- **Static analysis** — `clang-tidy` по правилам `.clang-tidy` (замечания считаются ошибками);
- **Tests & coverage** — сборка с `--coverage`, тесты, отчёт `gcovr`; покрытие строк меньше 90% роняет сборку;
- **Release** — при push в `main` или теге `lab2-v*`: статически собранная `polyclinic_app` и README
  в архиве `lab2-vX.Y.Z-linux-x64.tar.gz` публикуются в GitHub Releases.

## Структура проекта

Заголовки — по одному на модуль, реализация — отдельный `.cpp` на каждый класс, тесты — файл на модуль.
Стиль как в lab1: классы `PascalCase`, методы и поля `snake_case`.

```
lab2/
├── CMakeLists.txt
├── src/
│   ├── config.h  enums.h  exceptions.h
│   ├── core/        core.h + date.cpp, time_interval.cpp, address.cpp, contact_info.cpp, person.cpp
│   ├── treatment/   treatment.h + .cpp на класс
│   ├── pharmacy/  scheduling/  patients/  staff/  lab/  billing/  clinic/
├── cli/         cli.h + cli.cpp — меню и демо-данные
├── tests/
└── main.cpp
```

Заголовок подключает только модули, классы которых хранит по значению; остальное — через `class X;`.
Порядок модулей: `core → treatment, pharmacy, scheduling → patients, staff, lab → billing → clinic`.

Перечисления (`enums.h`): `BenefitCategory`, `AllergySeverity`, `CabinetType`, `AppointmentStatus`,
`ReferralType`, `PaymentMethod`.

## Классы

Указаны только поведения — методы с логикой предметной области. Конструкторы, геттеры и операторы
не перечислены и в счёт не входят.

### Модуль `core` — Базовые типы

Даты, время, адрес, контакты, человек.

#### Date

Календарная дата.

| Поле | Тип | Описание |
|---|---|---|
| `day` | `int` | день |
| `month` | `int` | месяц |
| `year` | `int` | год |

| Поведение | Что делает |
|---|---|
| `static bool is_valid(int day, int month, int year)` | существует ли дата |
| `int days_until(const Date& other) const` | сколько дней до другой даты |

Ассоциации: —

#### TimeInterval

Интервал внутри дня в минутах от полуночи (09:00 = 540).

| Поле | Тип | Описание |
|---|---|---|
| `start_minute` | `int` | начало |
| `end_minute` | `int` | конец |

| Поведение | Что делает |
|---|---|
| `bool overlaps(const TimeInterval& other) const` | пересекаются ли интервалы |
| `int duration_minutes() const` | длительность |

Ассоциации: —

#### Address

Адрес пациента (город один — город поликлиники).

| Поле | Тип | Описание |
|---|---|---|
| `street` | `std::string` | улица |
| `house` | `std::string` | дом |
| `apartment` | `int` | квартира, 0 — частный дом |

| Поведение | Что делает |
|---|---|
| `bool is_on_street(const std::string& street_name) const` | на этой ли улице — для прикрепления к участку |

Ассоциации: —

#### ContactInfo

Контакты.

| Поле | Тип | Описание |
|---|---|---|
| `phone` | `std::string` | +375XXXXXXXXX |
| `email` | `std::string` | может быть пустой |

| Поведение | Что делает |
|---|---|
| `static bool is_valid_phone(const std::string& phone)` | белорусский номер: +375, код оператора, 7 цифр |
| `static bool is_valid_email(const std::string& email)` | есть @ и точка в домене |

Ассоциации: —

#### Person

Человек: общая часть пациента и сотрудника.

| Поле | Тип | Описание |
|---|---|---|
| `first_name` | `std::string` | имя |
| `last_name` | `std::string` | фамилия |
| `birth_date` | `Date` | дата рождения |
| `address` | `Address` | адрес |
| `contacts` | `ContactInfo` | контакты |

| Поведение | Что делает |
|---|---|
| `int age_on(const Date& date) const` | полных лет на дату |
| `bool is_adult_on(const Date& date) const` | совершеннолетний ли |

Ассоциации: Date, Address, ContactInfo

### Модуль `patients` — Пациенты

Пациент, медкарта, аллергии, страховка, участок.

#### Patient : Person

Пациент.

| Поле | Тип | Описание |
|---|---|---|
| `patient_id` | `int` | номер |
| `card` | `MedicalCard` | медкарта |
| `insurance` | `std::optional<InsurancePolicy>` | полис ДМС, если есть |
| `allergies` | `std::vector<Allergy>` | аллергии |
| `benefit_category` | `BenefitCategory` | льгота |

| Поведение | Что делает |
|---|---|
| `bool is_allergic_to(const Medication& medication) const` | есть ли аллергия на препарат |
| `void add_allergy(const Allergy& allergy)` | добавить аллергию без дублей |
| `bool has_valid_insurance_on(const Date& date) const` | действует ли полис |

Ассоциации: Date, MedicalCard, Allergy, InsurancePolicy, Medication

#### MedicalCard

Медкарта.

| Поле | Тип | Описание |
|---|---|---|
| `card_number` | `std::string` | номер |
| `records` | `std::vector<MedicalRecord>` | записи о приёмах |
| `vaccinations` | `std::vector<VaccinationRecord>` | прививки |
| `referrals` | `std::vector<Referral>` | выданные направления |
| `sick_leaves` | `std::vector<SickLeave>` | выданные больничные |

| Поведение | Что делает |
|---|---|
| `void add_record(const MedicalRecord& record)` | добавить запись |
| `void add_vaccination(const VaccinationRecord& record)` | добавить прививку |
| `const VaccinationRecord* last_vaccination(const Vaccine& vaccine) const` | последняя доза вакцины или nullptr |
| `void add_referral(const Referral& referral)` | сохранить направление |
| `Referral& find_referral(int referral_id)` | направление по номеру; NotFoundException |
| `void add_sick_leave(const SickLeave& sick_leave)` | сохранить больничный |
| `SickLeave& find_sick_leave(const std::string& number)` | больничный по номеру; NotFoundException |

Ассоциации: MedicalRecord, Vaccine, VaccinationRecord, Referral, SickLeave

#### MedicalRecord

Запись в медкарте по итогам приёма.

| Поле | Тип | Описание |
|---|---|---|
| `date` | `Date` | дата |
| `doctor_id` | `int` | врач |
| `diagnosis` | `Diagnosis` | диагноз |
| `notes` | `std::string` | жалобы и заключение |

| Поведение | Что делает |
|---|---|

Ассоциации: Date, Diagnosis

#### Allergy

Аллергия.

| Поле | Тип | Описание |
|---|---|---|
| `substance` | `std::string` | вещество |
| `severity` | `AllergySeverity` | тяжесть |

| Поведение | Что делает |
|---|---|
| `bool affects(const Medication& medication) const` | содержит ли препарат это вещество |

Ассоциации: Medication

#### InsurancePolicy

Полис ДМС: оплачивает платные услуги в пределах лимита.

| Поле | Тип | Описание |
|---|---|---|
| `number` | `std::string` | номер |
| `company_name` | `std::string` | страховая |
| `valid_until` | `Date` | действует до |
| `coverage_limit` | `double` | лимит, BYN |
| `used_amount` | `double` | израсходовано |

| Поведение | Что делает |
|---|---|
| `bool is_valid_on(const Date& date) const` | действует ли |
| `double remaining_coverage() const` | остаток лимита |
| `double cover(double amount, const Date& date)` | сколько оплатит страховка; DocumentNotValidException |

Ассоциации: Date

#### District

Терапевтический участок.

| Поле | Тип | Описание |
|---|---|---|
| `number` | `int` | номер |
| `streets` | `std::vector<std::string>` | улицы |
| `therapist` | `Therapist*` | участковый терапевт |

| Поведение | Что делает |
|---|---|
| `bool serves(const Address& address) const` | входит ли адрес в участок |
| `void assign_therapist(Therapist& therapist)` | назначить терапевта |

Ассоциации: Address, Therapist

### Модуль `staff` — Персонал

Сотрудники, специальности, отделения.

#### Employee : Person

Сотрудник.

| Поле | Тип | Описание |
|---|---|---|
| `employee_id` | `int` | табельный номер |
| `hire_date` | `Date` | дата приёма |
| `monthly_rate` | `double` | оклад |

| Поведение | Что делает |
|---|---|
| `int years_of_service_on(const Date& date) const` | стаж |
| `double salary_with_seniority(const Date& date) const` | оклад + надбавка за стаж (с потолком) |

Ассоциации: Date

#### Specialization

Врачебная специальность.

| Поле | Тип | Описание |
|---|---|---|
| `code` | `std::string` | код |
| `name` | `std::string` | название |
| `slot_minutes` | `int` | длительность приёма |
| `requires_referral` | `bool` | нужно ли направление |

| Поведение | Что делает |
|---|---|
| `int slots_in(const TimeInterval& interval) const` | сколько приёмов в смене |

Ассоциации: TimeInterval

#### Doctor : Employee

Врач.

| Поле | Тип | Описание |
|---|---|---|
| `specialization` | `Specialization` | специальность |
| `schedule` | `Schedule` | расписание |

| Поведение | Что делает |
|---|---|
| `virtual bool can_treat(const Patient& patient, const Date& date) const` | может ли принять пациента |
| `Visit start_visit(Appointment& appointment, const std::string& complaints, const VitalSigns& vitals) const` | начать приём с жалобами и показателями; пациент должен быть отмечен |
| `Prescription prescribe(const Patient& patient, const Medication& medication, const Date& date) const` | рецепт; AllergyConflictException |
| `Referral refer(Patient& patient, ReferralType type, const std::string& target_code, const Date& date) const` | направление, сохраняется в медкарте |
| `SickLeave open_sick_leave(Patient& patient, const Diagnosis& diagnosis, const Date& start, int days) const` | больничный, сохраняется в медкарте; SickLeaveLimitExceededException |

Ассоциации: Date, Patient, Specialization, Schedule, Appointment, Diagnosis, Visit, Medication, Prescription, Referral, SickLeave

#### Therapist : Doctor

Участковый терапевт: принимает взрослых.

| Поле | Тип | Описание |
|---|---|---|
| `district` | `District*` | участок |

| Поведение | Что делает |
|---|---|
| `bool is_responsible_for(const Patient& patient) const` | с его ли участка пациент |

Ассоциации: Patient, District

#### Pediatrician : Doctor

Педиатр: принимает детей.

| Поле | Тип | Описание |
|---|---|---|
| `max_patient_age` | `int` | предельный возраст |

| Поведение | Что делает |
|---|---|
| `bool is_child(const Patient& patient, const Date& date) const` | подходит ли по возрасту |

Ассоциации: Date, Patient

#### Nurse : Employee

Медсестра.

| Поле | Тип | Описание |
|---|---|---|
| `cabinet` | `Cabinet*` | кабинет |
| `vaccination_certified` | `bool` | допуск к вакцинации |

| Поведение | Что делает |
|---|---|
| `VaccinationRecord vaccinate(Patient& patient, const Vaccine& vaccine, Inventory& inventory, const Date& date) const` | прививка: допуск, интервал, списание со склада |
| `void take_sample(LabOrder& order) const` | взять биоматериал |

Ассоциации: Date, Patient, Cabinet, LabOrder, Vaccine, VaccinationRecord, Inventory

#### Receptionist : Employee

Регистратор.

| Поле | Тип | Описание |
|---|---|---|
| `window_number` | `int` | окно |
| `tickets_issued` | `int` | выдано талонов |

| Поведение | Что делает |
|---|---|
| `Ticket issue_ticket(const Appointment& appointment)` | талон по записи |

Ассоциации: Appointment, Ticket

#### LabTechnician : Employee

Лаборант.

| Поле | Тип | Описание |
|---|---|---|
| `certified_test_codes` | `std::set<std::string>` | допуски к анализам |

| Поведение | Что делает |
|---|---|
| `bool is_certified_for(const LabTest& test) const` | есть ли допуск |
| `LabResult measure(const LabTest& test, double value, const Date& date) const` | результат; NotQualifiedException |

Ассоциации: Date, LabTest, LabResult

#### Department

Отделение.

| Поле | Тип | Описание |
|---|---|---|
| `name` | `std::string` | название |
| `doctors` | `std::vector<Doctor*>` | врачи |
| `cabinets` | `std::vector<Cabinet*>` | кабинеты |

| Поведение | Что делает |
|---|---|
| `void add_doctor(Doctor& doctor)` | добавить врача без дублей |
| `std::vector<Doctor*> find_by_specialization(const std::string& code) const` | врачи специальности |

Ассоциации: Doctor, Cabinet

### Модуль `scheduling` — Запись и очередь

Кабинеты, смены, слоты, запись, талоны, очередь.

#### Cabinet

Кабинет.

| Поле | Тип | Описание |
|---|---|---|
| `number` | `std::string` | номер |
| `floor` | `int` | этаж |
| `type` | `CabinetType` | назначение |

| Поведение | Что делает |
|---|---|
| `bool is_for_consultation() const` | можно ли вести в нём приём |

Ассоциации: —

#### WorkShift

Смена врача.

| Поле | Тип | Описание |
|---|---|---|
| `date` | `Date` | дата |
| `interval` | `TimeInterval` | часы |
| `cabinet` | `Cabinet*` | кабинет |

| Поведение | Что делает |
|---|---|
| `bool conflicts_with(const WorkShift& other) const` | та же дата и пересечение по времени |

Ассоциации: Date, TimeInterval, Cabinet

#### TimeSlot

Один приём в расписании.

| Поле | Тип | Описание |
|---|---|---|
| `date` | `Date` | дата |
| `interval` | `TimeInterval` | время |
| `booked` | `bool` | занят |

| Поведение | Что делает |
|---|---|
| `void book()` | занять; SlotAlreadyBookedException |
| `void release()` | освободить |

Ассоциации: Date, TimeInterval

#### Schedule

Расписание врача.

| Поле | Тип | Описание |
|---|---|---|
| `shifts` | `std::vector<WorkShift>` | смены |
| `slots` | `std::vector<TimeSlot>` | приёмы |

| Поведение | Что делает |
|---|---|
| `void add_shift(const WorkShift& shift, const Specialization& specialization)` | добавить смену и нарезать слоты; InvalidDataException при пересечении смен |
| `TimeSlot* find_free_slot(const Date& from)` | ближайший свободный слот или nullptr |
| `std::vector<TimeSlot*> free_slots_on(const Date& date)` | свободные слоты на день |
| `double load_on(const Date& date) const` | доля занятых слотов |

Ассоциации: Date, Specialization, WorkShift, TimeSlot

#### Appointment

Запись на приём.

| Поле | Тип | Описание |
|---|---|---|
| `appointment_id` | `int` | номер |
| `patient` | `Patient*` | пациент |
| `doctor` | `Doctor*` | врач |
| `slot` | `TimeSlot*` | время |
| `status` | `AppointmentStatus` | статус |

| Поведение | Что делает |
|---|---|
| `void cancel()` | отменить, освободить слот |
| `void mark_arrived()` | пациент пришёл |
| `void complete()` | приём завершён |

Ассоциации: Patient, Doctor, TimeSlot

#### BookingService

Запись на приём.

| Поле | Тип | Описание |
|---|---|---|
| `appointments` | `std::deque<Appointment>` | записи (deque: добавление не сдвигает старые записи, указатели на них остаются верными) |
| `next_id` | `int` | счётчик номеров |

| Поведение | Что делает |
|---|---|
| `Appointment& book(Patient& patient, Doctor& doctor, const Date& from, Referral* referral)` | записать: направление, лимит записей, can_treat, свободный слот |
| `void cancel(int appointment_id)` | отменить |
| `Appointment& reschedule(int appointment_id, const Date& new_from)` | перенести |
| `Appointment& find_by_id(int appointment_id)` | найти; NotFoundException |
| `std::vector<Appointment*> active_for(const Patient& patient)` | активные записи пациента |

Ассоциации: Date, Patient, Doctor, Appointment, Referral

#### Ticket

Талон.

| Поле | Тип | Описание |
|---|---|---|
| `number` | `std::string` | номер талона |
| `appointment` | `const Appointment*` | запись |

| Поведение | Что делает |
|---|---|

Ассоциации: Appointment

#### ElectronicQueue

Очередь у кабинета.

| Поле | Тип | Описание |
|---|---|---|
| `cabinet` | `Cabinet*` | кабинет |
| `tickets` | `std::deque<Ticket>` | ожидающие |
| `called_count` | `int` | вызвано |

| Поведение | Что делает |
|---|---|
| `void check_in(const Ticket& ticket)` | встать в очередь |
| `Ticket call_next()` | вызвать следующего; NotFoundException если пусто |
| `int position_of(const std::string& ticket_number) const` | место в очереди; NotFoundException |

Ассоциации: Cabinet, Ticket

### Модуль `treatment` — Приём и лечение

Диагнозы, осмотр, рецепты, направления, больничные.

#### Icd10Code

Код МКБ-10 (J06.9).

| Поле | Тип | Описание |
|---|---|---|
| `code` | `std::string` | код |

| Поведение | Что делает |
|---|---|
| `static bool is_valid_format(const std::string& code)` | буква + 2 цифры + необязательная .цифра |
| `bool is_same_category(const Icd10Code& other) const` | одна рубрика (J06 и J06.9) |

Ассоциации: —

#### Diagnosis

Диагноз.

| Поле | Тип | Описание |
|---|---|---|
| `code` | `Icd10Code` | код |
| `description` | `std::string` | формулировка |
| `chronic` | `bool` | хронический |

| Поведение | Что делает |
|---|---|

Ассоциации: Icd10Code

#### VitalSigns

Показатели осмотра.

| Поле | Тип | Описание |
|---|---|---|
| `temperature` | `double` | °C |
| `systolic` | `int` | верхнее давление |
| `diastolic` | `int` | нижнее давление |
| `pulse` | `int` | пульс |

| Поведение | Что делает |
|---|---|
| `bool has_fever() const` | температура выше порога |
| `bool is_hypertensive() const` | давление выше порога |

Ассоциации: —

#### Visit

Идущий приём.

| Поле | Тип | Описание |
|---|---|---|
| `appointment` | `Appointment*` | запись |
| `complaints` | `std::string` | жалобы |
| `vitals` | `VitalSigns` | показатели |
| `diagnoses` | `std::vector<Diagnosis>` | диагнозы |

| Поведение | Что делает |
|---|---|
| `void add_diagnosis(const Diagnosis& diagnosis)` | поставить диагноз |
| `MedicalRecord finish(MedicalCard& card, const Date& date, int doctor_id)` | завершить: запись в медкарту, запись на приём закрыта; без диагноза нельзя |

Ассоциации: Date, MedicalCard, MedicalRecord, Appointment, Diagnosis, VitalSigns

#### Medication

Препарат.

| Поле | Тип | Описание |
|---|---|---|
| `name` | `std::string` | название |
| `active_substance` | `std::string` | действующее вещество |
| `prescription_only` | `bool` | рецептурный |

| Поведение | Что делает |
|---|---|
| `bool contains(const std::string& substance) const` | содержит ли вещество |

Ассоциации: —

#### Prescription

Рецепт.

| Поле | Тип | Описание |
|---|---|---|
| `prescription_id` | `int` | номер |
| `patient_id` | `int` | пациент |
| `medication` | `Medication` | препарат |
| `issued_on` | `Date` | выписан |
| `redeemed` | `bool` | отоварен |

| Поведение | Что делает |
|---|---|
| `bool is_valid_on(const Date& date) const` | не просрочен и не отоварен |
| `void redeem(const Date& date)` | отоварить; DocumentNotValidException |

Ассоциации: Date, Medication

#### Referral

Направление к специалисту или на анализы.

| Поле | Тип | Описание |
|---|---|---|
| `referral_id` | `int` | номер |
| `patient_id` | `int` | пациент |
| `type` | `ReferralType` | куда |
| `target_code` | `std::string` | код специальности или анализа |
| `issued_on` | `Date` | выдано |
| `used` | `bool` | использовано |

| Поведение | Что делает |
|---|---|
| `bool is_valid_on(const Date& date) const` | не просрочено и не использовано |
| `void use(const Date& date)` | погасить; DocumentNotValidException |

Ассоциации: Date

#### SickLeave

Больничный.

| Поле | Тип | Описание |
|---|---|---|
| `number` | `std::string` | номер |
| `patient_id` | `int` | пациент |
| `diagnosis` | `Diagnosis` | диагноз |
| `start_date` | `Date` | начало |
| `days` | `int` | длительность |
| `closed` | `bool` | закрыт |

| Поведение | Что делает |
|---|---|
| `void extend(int extra_days, bool commission_approved)` | продлить; сверх лимита — только с комиссией |
| `void close()` | закрыть |
| `bool is_active_on(const Date& date) const` | действует ли на дату |

Ассоциации: Date, Diagnosis

### Модуль `lab` — Лаборатория

Анализы, заказы, результаты.

#### LabTest

Вид анализа.

| Поле | Тип | Описание |
|---|---|---|
| `code` | `std::string` | код |
| `name` | `std::string` | название |
| `norm_min` | `double` | нижняя норма |
| `norm_max` | `double` | верхняя норма |

| Поведение | Что делает |
|---|---|
| `bool is_within_norm(double value) const` | в норме ли значение |

Ассоциации: —

#### LabResult

Результат анализа.

| Поле | Тип | Описание |
|---|---|---|
| `test` | `LabTest` | анализ |
| `value` | `double` | значение |
| `measured_on` | `Date` | дата |

| Поведение | Что делает |
|---|---|
| `bool is_abnormal() const` | вне нормы |
| `std::string interpretation() const` | норма / повышен / понижен |

Ассоциации: Date, LabTest

#### LabOrder

Заказ анализов.

| Поле | Тип | Описание |
|---|---|---|
| `order_id` | `int` | номер |
| `tests` | `std::vector<LabTest>` | что сдать |
| `results` | `std::vector<LabResult>` | результаты |
| `sample_taken` | `bool` | биоматериал взят |

| Поведение | Что делает |
|---|---|
| `void mark_sample_taken()` | отметить забор |
| `void add_result(const LabResult& result)` | добавить результат (анализ из заказа, забор сделан) |
| `bool is_complete() const` | все результаты готовы |
| `std::vector<LabResult> abnormal_results() const` | отклонения |

Ассоциации: LabTest, LabResult

#### Laboratory

Лаборатория.

| Поле | Тип | Описание |
|---|---|---|
| `catalog` | `std::vector<LabTest>` | каталог |
| `orders` | `std::deque<LabOrder>` | заказы (deque: указатели на старые заказы остаются верными) |

| Поведение | Что делает |
|---|---|
| `void add_test(const LabTest& test)` | добавить анализ в каталог |
| `LabOrder& accept_order(Referral& referral, const std::vector<std::string>& test_codes, const Date& date)` | принять: направление в лабораторию, анализы из каталога, направление гасится |
| `const LabTest& find_test(const std::string& code) const` | анализ по коду; NotFoundException |
| `LabOrder& find_order(int order_id)` | заказ по номеру; NotFoundException |
| `std::vector<LabOrder*> pending_orders()` | незавершённые заказы |

Ассоциации: Date, Referral, LabTest, LabOrder

### Модуль `pharmacy` — Прививки и склад

Вакцины и склад расходников.

#### Vaccine

Вакцина.

| Поле | Тип | Описание |
|---|---|---|
| `name` | `std::string` | название |
| `doses_required` | `int` | доз в курсе |
| `min_interval_days` | `int` | дней между дозами |

| Поведение | Что делает |
|---|---|
| `bool is_interval_satisfied(const Date& last_dose, const Date& date) const` | прошёл ли интервал |

Ассоциации: Date

#### VaccinationRecord

Сделанная прививка.

| Поле | Тип | Описание |
|---|---|---|
| `vaccine` | `Vaccine` | вакцина |
| `date` | `Date` | дата |
| `dose_number` | `int` | номер дозы |

| Поведение | Что делает |
|---|---|
| `bool completes_course() const` | последняя ли доза |

Ассоциации: Date, Vaccine

#### StockItem

Позиция склада.

| Поле | Тип | Описание |
|---|---|---|
| `name` | `std::string` | название |
| `quantity` | `int` | остаток |
| `min_quantity` | `int` | порог дозаказа |

| Поведение | Что делает |
|---|---|
| `void add(int amount)` | приход на позицию |
| `void take(int amount)` | списать; InsufficientStockException |
| `bool needs_restock() const` | ниже порога |

Ассоциации: —

#### Inventory

Склад.

| Поле | Тип | Описание |
|---|---|---|
| `items` | `std::map<std::string, StockItem>` | позиции |

| Поведение | Что делает |
|---|---|
| `void add_item(const StockItem& item)` | завести позицию |
| `void restock(const std::string& name, int amount)` | приход; NotFoundException |
| `void consume(const std::string& name, int amount)` | расход; NotFoundException |
| `std::vector<StockItem> low_stock() const` | что дозаказать |

Ассоциации: StockItem

### Модуль `billing` — Платные услуги

Прейскурант, льготы, счета, оплата.

#### MedicalService

Платная услуга.

| Поле | Тип | Описание |
|---|---|---|
| `code` | `std::string` | код |
| `name` | `std::string` | название |
| `price` | `double` | цена, BYN |

| Поведение | Что делает |
|---|---|

Ассоциации: —

#### PriceList

Прейскурант.

| Поле | Тип | Описание |
|---|---|---|
| `services` | `std::vector<MedicalService>` | услуги |

| Поведение | Что делает |
|---|---|
| `void add_service(const MedicalService& service)` | добавить услугу |
| `const MedicalService& find(const std::string& code) const` | услуга по коду; NotFoundException |

Ассоциации: MedicalService

#### DiscountPolicy

Льготные скидки.

| Поле | Тип | Описание |
|---|---|---|
| `percent_by_category` | `std::map<BenefitCategory, double>` | процент по категории |

| Поведение | Что делает |
|---|---|
| `void set_discount(BenefitCategory category, double percent)` | задать процент для льготы |
| `double discount_for(const Patient& patient) const` | процент (не больше потолка) |
| `double apply(double price, const Patient& patient) const` | цена со скидкой |

Ассоциации: Patient

#### Invoice

Счёт.

| Поле | Тип | Описание |
|---|---|---|
| `invoice_id` | `int` | номер |
| `patient` | `Patient*` | пациент |
| `services` | `std::vector<MedicalService>` | услуги |
| `paid` | `bool` | оплачен |

| Поведение | Что делает |
|---|---|
| `void add_service(const MedicalService& service)` | добавить; InvoiceAlreadyPaidException |
| `double total(const DiscountPolicy& policy, const Date& date) const` | к оплате: скидка, затем остаток лимита страховки; у оплаченного 0 |
| `void close(const DiscountPolicy& policy, const Date& date)` | закрыть: списать страховку, отметить оплату; InvoiceAlreadyPaidException |

Ассоциации: Date, Patient, MedicalService, DiscountPolicy

#### Payment

Оплата.

| Поле | Тип | Описание |
|---|---|---|
| `invoice_id` | `int` | счёт |
| `amount` | `double` | внесено |
| `due` | `double` | к оплате |
| `method` | `PaymentMethod` | наличные / карта |

| Поведение | Что делает |
|---|---|
| `static Payment process(Invoice& invoice, double amount, PaymentMethod method, const DiscountPolicy& policy, const Date& date)` | оплатить: внесено не меньше суммы к оплате (иначе InvalidDataException), счёт закрывается |
| `double change() const` | сдача |

Ассоциации: Date, DiscountPolicy, Invoice

### Модуль `clinic` — Поликлиника и отчёты

Корневой объект для CLI и отчёты.

#### Polyclinic

Поликлиника.

| Поле | Тип | Описание |
|---|---|---|
| `name` | `std::string` | название |
| `departments` | `std::deque<Department>` | отделения (deque: ссылки на добавленные остаются верными) |
| `patients` | `std::deque<Patient>` | пациенты (deque: указатели из записей и счетов остаются верными) |
| `districts` | `std::deque<District>` | участки (deque: терапевты хранят указатель на участок) |
| `cabinets` | `std::map<std::string, Cabinet>` | кабинеты по номеру |
| `queues` | `std::map<std::string, ElectronicQueue>` | очередь каждого кабинета |
| `doctors` | `std::map<int, std::unique_ptr<Doctor>>` | врачи по табельному номеру (указатель: врач, терапевт или педиатр) |
| `nurses` | `std::map<int, Nurse>` | медсёстры |
| `technicians` | `std::map<int, LabTechnician>` | лаборанты |
| `receptionists` | `std::map<int, Receptionist>` | регистраторы |
| `vaccines` | `std::map<std::string, Vaccine>` | вакцины по названию |
| `next_invoice_id` | `int` | счётчик номеров счетов |
| `booking` | `BookingService` | запись |
| `laboratory` | `Laboratory` | лаборатория |
| `inventory` | `Inventory` | склад |
| `price_list` | `PriceList` | прейскурант |
| `discounts` | `DiscountPolicy` | льготы |
| `payments` | `std::vector<Payment>` | оплаты |

| Поведение | Что делает |
|---|---|
| `Patient& register_patient(const Person& person, BenefitCategory category, const std::optional<InsurancePolicy>& insurance)` | регистрация: адрес на участке поликлиники (иначе NotFoundException), номер по порядку |
| `District& add_district(const District& district)` | добавить участок |
| `Department& add_department(const Department& department)` | добавить отделение |
| `District& district_for(const Address& address)` | участок по адресу; NotFoundException |
| `Therapist* therapist_for(const Patient& patient)` | участковый терапевт пациента |
| `Patient& find_patient(int patient_id)` | NotFoundException |
| `Doctor& find_doctor(int employee_id)` | NotFoundException |
| `Cabinet& add_cabinet(const std::string& number, int floor, CabinetType type)` | добавить кабинет и его очередь |
| `Cabinet& find_cabinet(const std::string& number)` | NotFoundException |
| `ElectronicQueue& queue_of(const std::string& cabinet_number)` | очередь кабинета; NotFoundException |
| `Doctor& hire_doctor(std::unique_ptr<Doctor> doctor, const std::string& department_name)` | принять врача в отделение; табельный номер не повторяется |
| `Therapist& hire_therapist(const Employee& employee, const Specialization& specialization, const Address& district_address, const std::string& department_name)` | принять терапевта и закрепить за участком |
| `void hire_nurse(const Nurse& nurse)` | принять медсестру |
| `void hire_technician(const LabTechnician& technician)` | принять лаборанта |
| `void hire_receptionist(const Receptionist& receptionist)` | принять регистратора |
| `Nurse& find_nurse(int employee_id)` | NotFoundException |
| `LabTechnician& find_technician(int employee_id)` | NotFoundException |
| `Receptionist& find_receptionist(int employee_id)` | NotFoundException |
| `void add_vaccine(const Vaccine& vaccine)` | добавить вакцину |
| `const Vaccine& find_vaccine(const std::string& name) const` | NotFoundException |
| `Ticket check_in(int appointment_id, int receptionist_id, const std::string& cabinet_number)` | пациент отмечается, получает талон и встаёт в очередь кабинета |
| `Invoice create_invoice(int patient_id)` | новый счёт пациента с номером по порядку |
| `Payment pay(Invoice& invoice, double amount, PaymentMethod method, const Date& date)` | оплатить счёт по льготам поликлиники, сохранить платёж |

Ассоциации: Date, Address, Person, Patient, InsurancePolicy, District, Employee, Specialization, Doctor, Therapist, Nurse, LabTechnician, Receptionist, Department, Cabinet, ElectronicQueue, Ticket, Vaccine, BookingService, Laboratory, Inventory, PriceList, DiscountPolicy, Invoice, Payment

#### ReportGenerator

Отчёты.

| Поле | Тип | Описание |
|---|---|---|
| `clinic` | `const Polyclinic&` | данные |

| Поведение | Что делает |
|---|---|
| `std::map<int, double> doctor_workload(const Date& date) const` | загрузка врачей |
| `std::map<std::string, int> diagnosis_frequency() const` | частота диагнозов |
| `double revenue() const` | выручка: сколько заплатили пациенты |

Ассоциации: Date, Polyclinic

## Исключения (14)

Все в `exceptions.h`, наследуются от `PolyclinicException`.

| Исключение | Родитель | Когда бросается |
|---|---|---|
| `PolyclinicException` | `std::runtime_error` | базовое исключение проекта |
| `InvalidDataException` | `PolyclinicException` | некорректные данные или нарушение формата |
| `NotFoundException` | `PolyclinicException` | не найден пациент, врач, запись, анализ, услуга, позиция склада |
| `SlotAlreadyBookedException` | `PolyclinicException` | слот уже занят |
| `NoFreeSlotException` | `PolyclinicException` | у врача нет свободного времени |
| `AppointmentLimitExceededException` | `PolyclinicException` | слишком много активных записей |
| `ReferralRequiredException` | `PolyclinicException` | к специалисту без направления нельзя |
| `DocumentNotValidException` | `PolyclinicException` | рецепт, направление или полис просрочен / использован |
| `NotQualifiedException` | `PolyclinicException` | врач, медсестра или лаборант не может выполнить действие |
| `AllergyConflictException` | `PolyclinicException` | аллергия на препарат |
| `SickLeaveLimitExceededException` | `PolyclinicException` | больничный сверх лимита без комиссии |
| `VaccinationIntervalException` | `PolyclinicException` | не выдержан интервал между дозами |
| `InsufficientStockException` | `PolyclinicException` | не хватает на складе |
| `InvoiceAlreadyPaidException` | `PolyclinicException` | счёт уже оплачен |

## Сводная таблица

Формат: `Класс | число полей | число поведений | связанные классы`.

| Класс | Модуль | Наследует | Поля | Поведения | Ассоциации (связанные классы) |
|---|---|---|---|---|---|
| Date | core | — | 3 | 2 | — |
| TimeInterval | core | — | 2 | 2 | — |
| Address | core | — | 3 | 1 | — |
| ContactInfo | core | — | 2 | 2 | — |
| Person | core | — | 5 | 2 | Date, Address, ContactInfo |
| Patient | patients | Person | 5 | 3 | Date, MedicalCard, Allergy, InsurancePolicy, Medication |
| MedicalCard | patients | — | 5 | 7 | MedicalRecord, Vaccine, VaccinationRecord, Referral, SickLeave |
| MedicalRecord | patients | — | 4 | 0 | Date, Diagnosis |
| Allergy | patients | — | 2 | 1 | Medication |
| InsurancePolicy | patients | — | 5 | 3 | Date |
| District | patients | — | 3 | 2 | Address, Therapist |
| Employee | staff | Person | 3 | 2 | Date |
| Specialization | staff | — | 4 | 1 | TimeInterval |
| Doctor | staff | Employee | 2 | 5 | Date, Patient, Specialization, Schedule, Appointment, Diagnosis, Visit, Medication, Prescription, Referral, SickLeave |
| Therapist | staff | Doctor | 1 | 1 | Patient, District |
| Pediatrician | staff | Doctor | 1 | 1 | Date, Patient |
| Nurse | staff | Employee | 2 | 2 | Date, Patient, Cabinet, LabOrder, Vaccine, VaccinationRecord, Inventory |
| Receptionist | staff | Employee | 2 | 1 | Appointment, Ticket |
| LabTechnician | staff | Employee | 1 | 2 | Date, LabTest, LabResult |
| Department | staff | — | 3 | 2 | Doctor, Cabinet |
| Cabinet | scheduling | — | 3 | 1 | — |
| WorkShift | scheduling | — | 3 | 1 | Date, TimeInterval, Cabinet |
| TimeSlot | scheduling | — | 3 | 2 | Date, TimeInterval |
| Schedule | scheduling | — | 2 | 4 | Date, Specialization, WorkShift, TimeSlot |
| Appointment | scheduling | — | 5 | 3 | Patient, Doctor, TimeSlot |
| BookingService | scheduling | — | 2 | 5 | Date, Patient, Doctor, Appointment, Referral |
| Ticket | scheduling | — | 2 | 0 | Appointment |
| ElectronicQueue | scheduling | — | 3 | 3 | Cabinet, Ticket |
| Icd10Code | treatment | — | 1 | 2 | — |
| Diagnosis | treatment | — | 3 | 0 | Icd10Code |
| VitalSigns | treatment | — | 4 | 2 | — |
| Visit | treatment | — | 4 | 2 | Date, MedicalCard, MedicalRecord, Appointment, Diagnosis, VitalSigns |
| Medication | treatment | — | 3 | 1 | — |
| Prescription | treatment | — | 5 | 2 | Date, Medication |
| Referral | treatment | — | 6 | 2 | Date |
| SickLeave | treatment | — | 6 | 3 | Date, Diagnosis |
| LabTest | lab | — | 4 | 1 | — |
| LabResult | lab | — | 3 | 2 | Date, LabTest |
| LabOrder | lab | — | 4 | 4 | LabTest, LabResult |
| Laboratory | lab | — | 2 | 5 | Date, Referral, LabTest, LabOrder |
| Vaccine | pharmacy | — | 3 | 1 | Date |
| VaccinationRecord | pharmacy | — | 3 | 1 | Date, Vaccine |
| StockItem | pharmacy | — | 3 | 3 | — |
| Inventory | pharmacy | — | 1 | 4 | StockItem |
| MedicalService | billing | — | 3 | 0 | — |
| PriceList | billing | — | 1 | 2 | MedicalService |
| DiscountPolicy | billing | — | 1 | 3 | Patient |
| Invoice | billing | — | 4 | 3 | Date, Patient, MedicalService, DiscountPolicy |
| Payment | billing | — | 4 | 2 | Date, DiscountPolicy, Invoice |
| Polyclinic | clinic | — | 18 | 23 | Date, Address, Person, Patient, InsurancePolicy, District, Employee, Specialization, Doctor, Therapist, Nurse, LabTechnician, Receptionist, Department, Cabinet, ElectronicQueue, Ticket, Vaccine, BookingService, Laboratory, Inventory, PriceList, DiscountPolicy, Invoice, Payment |
| ReportGenerator | clinic | — | 1 | 3 | Date, Polyclinic |

## Итоговая статистика

| Показатель | Требование | Значение |
|---|---|---|
| Классы предметной области | ≥ 50 | 51 (+ 14 классов исключений) |
| Поля | ≥ 150 | 168 |
| Уникальные поведения | ≥ 100 | 132 |
| Ассоциации | ≥ 30 | 130 |
| Собственные исключения | ≥ 12 | 14 |
| Наследование | — | 8 классов-наследников |

Ассоциация считается, когда класс использует другой класс как поле или как параметр / результат метода
(наследование отдельно). Счёт автоматический по таблицам выше.
