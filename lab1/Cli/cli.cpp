#include "Cli/cli.h"
#include <fstream>
#include <limits>
#include <map>
#include <stdexcept>

namespace
{

/// Пункты главного меню.
enum MainMenuItem
{
    MAIN_EXIT = 0,
    MAIN_RECTANGLE = 1,
    MAIN_POST_MACHINE = 2
};

/// Пункты меню прямоугольника (номера совпадают с RECTANGLE_MENU).
enum RectangleMenuItem
{
    RECT_BACK = 0,
    RECT_SHOW,
    RECT_SET,
    RECT_VERTICES,
    RECT_MOVE,
    RECT_RESIZE,
    RECT_PRE_INCREMENT,
    RECT_POST_INCREMENT,
    RECT_PRE_DECREMENT,
    RECT_POST_DECREMENT,
    RECT_UNION_ASSIGN,
    RECT_UNION,
    RECT_INTERSECTION_ASSIGN,
    RECT_INTERSECTION,
    RECT_EQUAL,
    RECT_NOT_EQUAL
};

/// Пункты меню машины Поста (номера совпадают с POST_MACHINE_MENU).
enum PostMachineMenuItem
{
    POST_BACK = 0,
    POST_SHOW,
    POST_ADD_COMMAND,
    POST_LOAD_PROGRAM,
    POST_MARK_CELLS,
    POST_RUN,
    POST_EQUAL,
    POST_NOT_EQUAL,
    POST_REMOVE_RULE,
    POST_LIST_RULES
};

const char* const MAIN_MENU =
    "\n=== Главное меню ===\n"
    "1. Работа с прямоугольником (Rectangle)\n"
    "2. Работа с машиной Поста (PostMachine)\n"
    "0. Выход\n"
    "Выбор: ";

const char* const RECTANGLE_MENU =
    "\n--- Прямоугольник: меню ---\n"
    "1. Показать текущий прямоугольник (operator<<)\n"
    "2. Задать новые точки (set_vects)\n"
    "3. Показать список вершин (get_vects)\n"
    "4. Переместить (change_position)\n"
    "5. Изменить размер (change_size)\n"
    "6. Префиксный инкремент (++rect)\n"
    "7. Постфиксный инкремент (rect++)\n"
    "8. Префиксный декремент (--rect)\n"
    "9. Постфиксный декремент (rect--)\n"
    "10. Объединить с другим прямоугольником (+=)\n"
    "11. Объединение с другим прямоугольником, новый результат (+)\n"
    "12. Пересечь с другим прямоугольником (-=)\n"
    "13. Пересечение с другим прямоугольником, новый результат (-)\n"
    "14. Сравнить на равенство с другим прямоугольником (==)\n"
    "15. Сравнить на неравенство с другим прямоугольником (!=)\n"
    "0. Назад\n"
    "Выбор: ";

const char* const POST_MACHINE_MENU =
    "\n--- Машина Поста: меню ---\n"
    "1. Показать состояние ленты (operator<<)\n"
    "2. Добавить/заменить команду программы (set_command)\n"
    "3. Загрузить программу целиком (load_program)\n"
    "4. Отметить ячейки на ленте (operator>>)\n"
    "5. Запустить программу (step)\n"
    "6. Сравнить на равенство с другой машиной (==)\n"
    "7. Сравнить на неравенство с другой машиной (!=)\n"
    "8. Удалить правило (remove_command)\n"
    "9. Показать правила (get_program)\n"
    "0. Назад (для новой машины зайдите в меню повторно)\n"
    "Выбор: ";

const char* const UNKNOWN_ITEM = "Неизвестный пункт меню\n";
const char* const COMMAND_PROMPT = "Тип команды (0-MARK, 1-ERASE, 2-LEFT, 3-RIGHT, 4-IF, 5-STOP): ";
const char* const LOG_FLAG = "-log";
const int FILE_ARGUMENT = 1;
const int LOG_ARGUMENT = 2;
const int EXIT_SUCCESS_CODE = 0;
const int FILE_ERROR_CODE = 1;

}

Cli::Cli(std::istream& input, std::ostream& output, std::ostream& error)
    : in(input), out(output), err(error)
{
}

// ----------------------------------------------------------------------
// Чтение данных
// ----------------------------------------------------------------------

int Cli::read_int(const std::string& prompt)
{
    int value = 0;
    out << prompt;
    while(!(in >> value))
    {
        if(in.eof())
        {
            return 0;
        }
        in.clear();
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        out << "Введите целое число: ";
    }
    return value;
}

Vect Cli::read_vect(const std::string& name)
{
    int x = read_int(name + " x: ");
    int y = read_int(name + " y: ");
    return Vect(x, y);
}

Rectangle Cli::read_rectangle()
{
    Vect first = read_vect("Точка 1");
    Vect second = read_vect("Точка 2");
    return Rectangle(first, second);
}

Rectangle Cli::read_second_rectangle()
{
    out << "Второй прямоугольник:\n";
    return read_rectangle();
}

Command Cli::read_command()
{
    const int stop_type = static_cast<int>(CommandType::STOP);
    int type_value = read_int(COMMAND_PROMPT);
    if(type_value < 0 || type_value > stop_type)
    {
        out << "Неизвестный тип, будет использован STOP\n";
        type_value = stop_type;
    }

    CommandType type = static_cast<CommandType>(type_value);
    int next1 = read_int("Следующая строка (next1): ");
    int next2 = 0;
    if(type == CommandType::IF)
    {
        next2 = read_int("Следующая строка, если ячейка не пуста (next2): ");
    }
    return Command(type, next1, next2);
}

PostMachine Cli::read_post_machine()
{
    int tape_size = read_int("Размер ленты: ");
    int start_pos = read_int("Начальное положение головки: ");
    return PostMachine(tape_size, start_pos);
}

PostMachine Cli::read_second_machine()
{
    out << "Вторая машина:\n";
    return read_post_machine();
}

void Cli::print_comparison(bool equal)
{
    out << (equal ? "Равны\n" : "Не равны\n");
}

// ----------------------------------------------------------------------
// Главное меню
// ----------------------------------------------------------------------

int Cli::run(int argc, char* argv[])
{
    if(argc > FILE_ARGUMENT)
    {
        bool log = argc > LOG_ARGUMENT && std::string(argv[LOG_ARGUMENT]) == LOG_FLAG;
        return run_file(argv[FILE_ARGUMENT], log);
    }
    main_menu();
    return EXIT_SUCCESS_CODE;
}

void Cli::main_menu()
{
    int choice = read_int(MAIN_MENU);
    while(choice != MAIN_EXIT)
    {
        switch(choice)
        {
            case MAIN_RECTANGLE: rectangle_menu(); break;
            case MAIN_POST_MACHINE: post_machine_menu(); break;
            default: out << UNKNOWN_ITEM; break;
        }
        choice = read_int(MAIN_MENU);
    }
}

// ----------------------------------------------------------------------
// Прямоугольник
// ----------------------------------------------------------------------

void Cli::rectangle_menu()
{
    out << "Создание прямоугольника по двум точкам\n";
    Rectangle rectangle = read_rectangle();

    int choice = read_int(RECTANGLE_MENU);
    while(choice != RECT_BACK)
    {
        rectangle_action(choice, rectangle);
        choice = read_int(RECTANGLE_MENU);
    }
}

void Cli::rectangle_action(int choice, Rectangle& rectangle)
{
    if(change_rectangle(choice, rectangle))
    {
        out << rectangle;
    }
    else if(!inspect_rectangle(choice, rectangle))
    {
        out << UNKNOWN_ITEM;
    }
}

/// Пункты меню, которые меняют текущий прямоугольник.
bool Cli::change_rectangle(int choice, Rectangle& rectangle)
{
    switch(choice)
    {
        case RECT_SHOW: break;
        case RECT_SET: rectangle = read_rectangle(); break;
        case RECT_MOVE: move_rectangle(rectangle); break;
        case RECT_RESIZE: resize_rectangle(rectangle); break;
        case RECT_PRE_INCREMENT: ++rectangle; break;
        // cppcheck-suppress postfixOperator ; пункт меню нужен именно для проверки постфиксной формы
        case RECT_POST_INCREMENT: print_old_value(rectangle++); break;
        case RECT_PRE_DECREMENT: --rectangle; break;
        // cppcheck-suppress postfixOperator ; пункт меню нужен именно для проверки постфиксной формы
        case RECT_POST_DECREMENT: print_old_value(rectangle--); break;
        case RECT_UNION_ASSIGN: rectangle += read_second_rectangle(); break;
        case RECT_INTERSECTION_ASSIGN: rectangle -= read_second_rectangle(); break;
        default: return false;
    }
    return true;
}

/// Пункты меню, которые только читают текущий прямоугольник.
bool Cli::inspect_rectangle(int choice, const Rectangle& rectangle)
{
    switch(choice)
    {
        case RECT_VERTICES: print_vects(rectangle); break;
        case RECT_UNION:
        case RECT_INTERSECTION:
        case RECT_EQUAL:
        case RECT_NOT_EQUAL: binary_rectangle_action(choice, rectangle); break;
        default: return false;
    }
    return true;
}

/// Операции, которым нужен второй прямоугольник и которые не меняют первый.
void Cli::binary_rectangle_action(int choice, const Rectangle& rectangle)
{
    Rectangle other = read_second_rectangle();
    switch(choice)
    {
        case RECT_UNION: out << "Результат:\n" << rectangle + other; break;
        case RECT_INTERSECTION: out << "Результат:\n" << rectangle - other; break;
        case RECT_EQUAL: print_comparison(rectangle == other); break;
        default: print_comparison(!(rectangle != other)); break;
    }
}

/// Постфиксные ++/-- возвращают значение ДО изменения — показываем его.
void Cli::print_old_value(const Rectangle& old_value)
{
    out << "Возвращено (значение до изменения):\n" << old_value << "Стало:\n";
}

void Cli::move_rectangle(Rectangle& rectangle)
{
    int dif_x = read_int("Сдвиг по x: ");
    int dif_y = read_int("Сдвиг по y: ");
    rectangle.change_position(dif_x, dif_y);
}

void Cli::resize_rectangle(Rectangle& rectangle)
{
    int dif_x = read_int("Изменение ширины: ");
    int dif_y = read_int("Изменение высоты: ");
    rectangle.change_size(dif_x, dif_y);
}

void Cli::print_vects(const Rectangle& rectangle)
{
    out << "Вершины (left-bottom, left-top, right-bottom, right-top):\n";
    for(const Vect& vect : rectangle.get_vects())
    {
        out << vect << " ";
    }
    out << "\n";
}

// ----------------------------------------------------------------------
// Машина Поста
// ----------------------------------------------------------------------

void Cli::post_machine_menu()
{
    PostMachine machine = read_post_machine();

    int choice = read_int(POST_MACHINE_MENU);
    while(choice != POST_BACK)
    {
        post_machine_action(choice, machine);
        choice = read_int(POST_MACHINE_MENU);
    }
}

void Cli::post_machine_action(int choice, PostMachine& machine)
{
    switch(choice)
    {
        case POST_SHOW: out << machine; break;
        case POST_ADD_COMMAND: add_command(machine); break;
        case POST_LOAD_PROGRAM: load_whole_program(machine); break;
        case POST_MARK_CELLS: mark_cells(machine); break;
        case POST_RUN: run_program(machine); break;
        case POST_EQUAL: print_comparison(machine == read_second_machine()); break;
        case POST_NOT_EQUAL: print_comparison(!(machine != read_second_machine())); break;
        case POST_REMOVE_RULE: remove_rule(machine); break;
        case POST_LIST_RULES: print_rules(machine); break;
        default: out << UNKNOWN_ITEM; break;
    }
}

void Cli::add_command(PostMachine& machine)
{
    int line = read_int("Номер строки программы: ");
    Command command = read_command();
    machine.set_command(line, command);
    out << "Команда сохранена\n";
}

void Cli::load_whole_program(PostMachine& machine)
{
    int count = read_int("Сколько команд в программе: ");
    std::map<int, Command> program;
    for(int index = 0; index < count; index++)
    {
        int line = read_int("Номер строки: ");
        program[line] = read_command();
    }
    machine.load_program(program);
    out << "Программа загружена\n";
}

void Cli::mark_cells(PostMachine& machine)
{
    out << "Введите количество ячеек и их позиции (через пробел/Enter): ";
    if(!(in >> machine))
    {
        err << "Неверный ввод\n";
        in.clear();
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

void Cli::remove_rule(PostMachine& machine)
{
    int line = read_int("Номер строки для удаления: ");
    if(machine.remove_command(line))
    {
        out << "Правило удалено\n";
    }
    else
    {
        err << "Правило на строке " << line << " не найдено\n";
    }
}

void Cli::print_rules(const PostMachine& machine)
{
    for(const auto& rule : machine.get_program())
    {
        out << rule.first << ": " << rule.second << "\n";
    }
}

void Cli::run_program(PostMachine& machine)
{
    int current_line = read_int("С какой строки начать: ");
    int debug_flag = read_int("Пошаговый режим? (1 - да, 0 - нет): ");
    execute_program(machine, current_line, debug_flag != 0);
}

void Cli::execute_program(PostMachine& machine, int current_line, bool log)
{
    try
    {
        for(int steps = 0; steps < PostMachine::DEFAULT_STEP_LIMIT; steps++)
        {
            if(log)
            {
                out << "Command line: " << current_line << machine;
            }
            if(!machine.step(current_line))
            {
                out << "Program executed successfully\n" << machine;
                return;
            }
        }
        err << "Программа не остановилась за " << PostMachine::DEFAULT_STEP_LIMIT
            << " шагов: похоже на бесконечный цикл (нет пути до STOP)\n";
        out << machine;
    }
    catch(const std::out_of_range& error)
    {
        err << error.what() << "\n";
    }
}

int Cli::run_file(const std::string& path, bool log)
{
    std::ifstream file(path);
    int tape_size = 0;
    int head = 0;
    int entry_line = 0;
    if(!(file >> tape_size >> head))
    {
        err << "Не удалось прочитать файл " << path << "\n";
        return FILE_ERROR_CODE;
    }

    PostMachine machine(tape_size, head);
    if(!(file >> machine >> entry_line) || !machine.load_program(file))
    {
        err << "Неверный формат файла " << path << "\n";
        return FILE_ERROR_CODE;
    }
    execute_program(machine, entry_line, log);
    return EXIT_SUCCESS_CODE;
}
