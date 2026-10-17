#include "Cli/cli.h"
#include <fstream>
#include <limits>
#include <map>
#include <stdexcept>

namespace
{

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
    "10. Сложить с другим прямоугольником (+=)\n"
    "11. Сумма с другим прямоугольником, новый результат (+)\n"
    "12. Пересечь с другим прямоугольником (-=)\n"
    "13. Разность с другим прямоугольником, новый результат (-)\n"
    "14. Сравнить на равенство с другим прямоугольником (==)\n"
    "15. Сравнить на неравенство с другим прямоугольником (!=)\n"
    "0. Назад\n"
    "Выбор: ";

const char* const POST_MACHINE_MENU =
    "\n--- Машина Поста: меню ---\n"
    "1. Показать состояние ленты (print_state / operator<<)\n"
    "2. Добавить/заменить команду программы (load_program)\n"
    "3. Загрузить программу целиком (load_program)\n"
    "4. Отметить ячейки на ленте (set_values / operator>>)\n"
    "5. Запустить программу (run)\n"
    "6. Сравнить на равенство с другой машиной (==)\n"
    "7. Сравнить на неравенство с другой машиной (!=)\n"
    "8. Удалить правило (remove_command)\n"
    "9. Показать правила (get_program)\n"
    "0. Назад (для новой машины зайдите в меню повторно)\n"
    "Выбор: ";

const char* const COMMAND_PROMPT = "Тип команды (0-MARK, 1-ERASE, 2-LEFT, 3-RIGHT, 4-IF, 5-STOP): ";
const char* const LOG_FLAG = "-log";
const int FILE_ARGUMENT = 1;
const int LOG_ARGUMENT = 2;
const int FILE_ERROR = 1;
const int STOP_TYPE = 5;
const int FIRST_BINARY_RECTANGLE_ACTION = 10;
const int LAST_BINARY_RECTANGLE_ACTION = 15;

}

Cli::Cli(std::istream& input, std::ostream& output, std::ostream& error)
    : in(input), out(output), err(error)
{
}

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

void Cli::print_vects(const Rectangle& rectangle)
{
    out << "Вершины (left-bottom, left-top, right-bottom, right-top):\n";
    for(const Vect& vect : rectangle.get_vects())
    {
        out << "(" << vect.x << ", " << vect.y << ") ";
    }
    out << "\n";
}

void Cli::rectangle_action(int choice, Rectangle& rectangle)
{
    Rectangle other;
    if(choice >= FIRST_BINARY_RECTANGLE_ACTION && choice <= LAST_BINARY_RECTANGLE_ACTION)
    {
        out << "Второй прямоугольник:\n";
        other = read_rectangle();
    }

    switch(choice)
    {
        case 1: break;
        case 2: rectangle = read_rectangle(); break;
        case 3: print_vects(rectangle); return;
        case 4:
        {
            int dif_x = read_int("Сдвиг по x: ");
            int dif_y = read_int("Сдвиг по y: ");
            rectangle.change_position(dif_x, dif_y);
            break;
        }
        case 5:
        {
            int dif_x = read_int("Изменение ширины: ");
            int dif_y = read_int("Изменение высоты: ");
            rectangle.change_size(dif_x, dif_y);
            break;
        }
        case 6: ++rectangle; break;
        case 7: rectangle++; break;
        case 8: --rectangle; break;
        case 9: rectangle--; break;
        case 10: rectangle += other; break;
        case 11: out << "Результат:\n" << rectangle + other; return;
        case 12: rectangle -= other; break;
        case 13: out << "Результат:\n" << rectangle - other; return;
        case 14:
        case 15:
            if(rectangle == other)
            {
                out << "Равны\n";
            }
            else
            {
                out << "Не равны\n";
            }
            return;
        default: out << "Неизвестный пункт меню\n"; return;
    }
    out << rectangle;
}

void Cli::rectangle_menu()
{
    out << "Создание прямоугольника по двум точкам\n";
    Rectangle rectangle = read_rectangle();

    while(true)
    {
        out << RECTANGLE_MENU;
        int choice = read_int("");
        if(choice == 0)
        {
            return;
        }
        rectangle_action(choice, rectangle);
    }
}

Command Cli::read_command()
{
    int type_value = read_int(COMMAND_PROMPT);
    if(type_value < 0 || type_value > STOP_TYPE)
    {
        out << "Неизвестный тип, будет использован STOP\n";
        type_value = STOP_TYPE;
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
        bool running = true;
        while(running)
        {
            if(log)
            {
                out << "Command line: " << current_line << machine;
            }
            running = machine.step(current_line);
        }
    }
    catch(const std::out_of_range& error)
    {
        err << error.what() << "\n";
        return;
    }
    out << "Program executed successfully\n" << machine;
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
        return FILE_ERROR;
    }

    PostMachine machine(tape_size, head);
    if(!(file >> machine >> entry_line) || !machine.load_program(file))
    {
        err << "Неверный формат файла " << path << "\n";
        return FILE_ERROR;
    }
    execute_program(machine, entry_line, log);
    return 0;
}

bool Cli::post_machine_action(int choice, PostMachine& machine)
{
    std::map<int, Command> program = machine.get_program();

    if(choice == 2)
    {
        int line = read_int("Номер строки программы: ");
        program[line] = read_command();
        machine.load_program(program);
        out << "Команда сохранена\n";
    }
    else if(choice == 3)
    {
        int count = read_int("Сколько команд в программе: ");
        program.clear();
        for(int i = 0; i < count; i++)
        {
            int line = read_int("Номер строки: ");
            program[line] = read_command();
        }
        machine.load_program(program);
        out << "Программа загружена\n";
    }
    else if(choice == 4)
    {
        out << "Введите количество ячеек и их позиции (через пробел/Enter): ";
        if(!(in >> machine))
        {
            err << "Неверный ввод\n";
            in.clear();
            in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
    else if(choice == 5)
    {
        run_program(machine);
    }
    else if(choice == 8)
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
    else if(choice == 9)
    {
        for(const auto& rule : program)
        {
            out << rule.first << ": " << static_cast<int>(rule.second.type) << " " << rule.second.next1 << " " << rule.second.next2 << "\n";
        }
    }
    else
    {
        return false;
    }
    return true;
}

void Cli::post_machine_menu()
{
    PostMachine machine = read_post_machine();

    while(true)
    {
        out << POST_MACHINE_MENU;
        int choice = read_int("");
        if(choice == 0)
        {
            return;
        }
        if(post_machine_action(choice, machine))
        {
            continue;
        }

        if(choice == 1)
        {
            out << machine;
        }
        else if(choice == 6 || choice == 7)
        {
            out << "Вторая машина:\n";
            PostMachine other = read_post_machine();
            if(machine == other)
            {
                out << "Машины равны\n";
            }
            else
            {
                out << "Машины не равны\n";
            }
        }
        else
        {
            out << "Неизвестный пункт меню\n";
        }
    }
}

int Cli::run(int argc, char* argv[])
{
    if(argc > FILE_ARGUMENT)
    {
        bool log = (argc > LOG_ARGUMENT && std::string(argv[LOG_ARGUMENT]) == LOG_FLAG);
        return run_file(argv[FILE_ARGUMENT], log);
    }

    while(true)
    {
        out << MAIN_MENU;
        int choice = read_int("");
        if(choice == 0)
        {
            return 0;
        }
        if(choice == 1)
        {
            rectangle_menu();
        }
        else if(choice == 2)
        {
            post_machine_menu();
        }
        else
        {
            out << "Неизвестный пункт меню\n";
        }
    }
}
