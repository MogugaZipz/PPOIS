#ifndef CLI_H
#define CLI_H

#include <iostream>
#include <string>
#include "Rectangle/rectangle.h"
#include "PostMachine/post_machine.h"

/**
 * @brief Консольный интерфейс программы.
 *
 * Единственный класс проекта, работающий с потоками ввода-вывода.
 * Классы предметной области (Rectangle, PostMachine) о нём ничего не знают.
 */
class Cli
{
private:
    std::istream& in;
    std::ostream& out;
    std::ostream& err;

    int read_int(const std::string& prompt);
    Vect read_vect(const std::string& name);
    Rectangle read_rectangle();
    Rectangle read_second_rectangle();
    Command read_command();
    PostMachine read_post_machine();
    PostMachine read_second_machine();
    void print_comparison(bool equal);

    void main_menu();

    void rectangle_menu();
    void rectangle_action(int choice, Rectangle& rectangle);
    bool change_rectangle(int choice, Rectangle& rectangle);
    bool inspect_rectangle(int choice, const Rectangle& rectangle);
    void binary_rectangle_action(int choice, const Rectangle& rectangle);
    void print_old_value(const Rectangle& old_value);
    void move_rectangle(Rectangle& rectangle);
    void resize_rectangle(Rectangle& rectangle);
    void print_vects(const Rectangle& rectangle);

    void post_machine_menu();
    void post_machine_action(int choice, PostMachine& machine);
    void add_command(PostMachine& machine);
    void load_whole_program(PostMachine& machine);
    void mark_cells(PostMachine& machine);
    void remove_rule(PostMachine& machine);
    void print_rules(const PostMachine& machine);
    void run_program(PostMachine& machine);
    void execute_program(PostMachine& machine, int current_line, bool log);
    int run_file(const std::string& path, bool log);

public:
    /**
     * @param input поток ввода
     * @param output поток вывода
     * @param error поток сообщений об ошибках
     */
    Cli(std::istream& input, std::ostream& output, std::ostream& error);

    /**
     * @brief Запускает программу.
     *
     * Без аргументов показывает главное меню и работает до выбора пункта «Выход».
     * Если указан путь к файлу, выполняет программу машины Поста из него; флаг
     * `-log` после пути включает вывод состояния после каждого правила.
     * Формат файла: размер ленты и положение головки; количество отмеченных
     * ячеек и их позиции; номер начальной строки; далее строки программы
     * (номер, тип команды 0-5, next1 и, для IF, next2).
     *
     * @param argc количество аргументов командной строки
     * @param argv аргументы командной строки
     * @return код завершения программы
     */
    int run(int argc, char* argv[]);
};

#endif
