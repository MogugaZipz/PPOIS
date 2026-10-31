#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include "catch.hpp"
#include "Cli/cli.h"

namespace
{

struct CliResult
{
    int code;
    std::string output;
    std::string errors;
};

CliResult run_cli_with_arguments(const std::string& input_text, int argc, char* argv[])
{
    std::istringstream input(input_text);
    std::ostringstream output;
    std::ostringstream errors;
    Cli cli(input, output, errors);
    int code = cli.run(argc, argv);
    return {code, output.str(), errors.str()};
}

CliResult run_cli(const std::string& input_text)
{
    char program_name[] = "program";
    char* arguments[] = {program_name};
    return run_cli_with_arguments(input_text, 1, arguments);
}

void write_file(const std::string& path, const std::string& content)
{
    std::ofstream file(path);
    file << content;
}

CliResult run_file(const std::string& path, bool log)
{
    char program_name[] = "program";
    char log_flag[] = "-log";
    std::string path_copy = path;
    char* arguments[] = {program_name, &path_copy[0], log_flag};
    int argc = 2;
    if(log)
    {
        argc = 3;
    }
    return run_cli_with_arguments("", argc, arguments);
}

bool contains(const std::string& text, const std::string& part)
{
    return text.find(part) != std::string::npos;
}

}

TEST_CASE("Cli: exit and unknown main menu item")
{
    CliResult result = run_cli("0\n");
    REQUIRE(result.code == 0);
    REQUIRE(contains(result.output, "Главное меню"));

    result = run_cli("7\n0\n");
    REQUIRE(contains(result.output, "Неизвестный пункт меню"));
}

TEST_CASE("Cli: invalid number is asked again")
{
    CliResult result = run_cli("abc\n0\n");
    REQUIRE(contains(result.output, "Введите целое число"));
}

TEST_CASE("Cli: rectangle show and vertices")
{
    CliResult result = run_cli("1\n0 0 2 3\n1\n3\n0\n0\n");
    REQUIRE(contains(result.output, "Right top: (2, 3)"));
    REQUIRE(contains(result.output, "(0, 0) (0, 3) (2, 0) (2, 3)"));
}

TEST_CASE("Cli: rectangle changes")
{
    CliResult result = run_cli(
        "1\n0 0 2 2\n"
        "2\n1 1 3 3\n"
        "4\n1\n1\n"
        "5\n1\n1\n"
        "6\n7\n8\n9\n"
        "0\n0\n");
    REQUIRE(contains(result.output, "Left bottom: (1, 1)"));
    REQUIRE(contains(result.output, "Left bottom: (2, 2)"));
    REQUIRE(contains(result.output, "Right top: (6, 6)"));
}

TEST_CASE("Cli: rectangle operations with second rectangle")
{
    CliResult result = run_cli(
        "1\n0 0 2 2\n"
        "10\n1 1 4 4\n"
        "11\n0 0 1 1\n"
        "0\n0\n");
    REQUIRE(contains(result.output, "Результат:"));
    REQUIRE(contains(result.output, "Right top: (4, 4)"));
}

TEST_CASE("Cli: rectangle comparison")
{
    CliResult equal = run_cli("1\n0 0 1 1\n14\n0 0 1 1\n15\n0 0 1 1\n0\n0\n");
    REQUIRE(contains(equal.output, "Равны"));
    REQUIRE_FALSE(contains(equal.output, "Не равны"));

    CliResult different = run_cli("1\n0 0 1 1\n14\n5 5 6 6\n15\n5 5 6 6\n0\n0\n");
    REQUIRE(contains(different.output, "Не равны"));
}

TEST_CASE("Cli: unknown rectangle menu item")
{
    CliResult result = run_cli("1\n0 0 1 1\n99\n0\n0\n");
    REQUIRE(contains(result.output, "Неизвестный пункт меню"));
}

TEST_CASE("Cli: post machine program runs")
{
    CliResult result = run_cli(
        "2\n5\n2\n"
        "3\n3\n0\n0\n1\n1\n3\n2\n2\n5\n0\n"
        "5\n0\n0\n"
        "1\n"
        "0\n0\n");
    REQUIRE(contains(result.output, "Программа загружена"));
    REQUIRE(contains(result.output, "Program executed successfully"));
    REQUIRE(contains(result.output, "Tape:  0 0 1 0 0"));
}

TEST_CASE("Cli: post machine single command and step by step mode")
{
    CliResult result = run_cli(
        "2\n5\n2\n"
        "2\n0\n0\n1\n"
        "2\n1\n4\n3\n4\n"
        "2\n2\n5\n2\n"
        "5\n0\n1\n"
        "0\n0\n");
    REQUIRE(contains(result.output, "Команда сохранена"));
    REQUIRE(contains(result.output, "Command line: 0"));
    REQUIRE(contains(result.output, "Command line: 1"));
}

TEST_CASE("Cli: unknown command type becomes STOP")
{
    CliResult result = run_cli("2\n5\n2\n2\n0\n9\n0\n5\n0\n0\n0\n0\n");
    REQUIRE(contains(result.output, "будет использован STOP"));
    REQUIRE(contains(result.output, "Program executed successfully"));
}

TEST_CASE("Cli: missing command is reported to error stream")
{
    CliResult result = run_cli("2\n5\n2\n5\n7\n0\n0\n0\n");
    REQUIRE(contains(result.errors, "Command on line 7 not found"));
}

TEST_CASE("Cli: tape cells input")
{
    CliResult good = run_cli("2\n5\n2\n4\n2 0 4\n1\n0\n0\n");
    REQUIRE(good.errors.empty());
    REQUIRE(contains(good.output, "Tape:  1 0 0 0 1"));
}

TEST_CASE("Cli: program is run from file")
{
    const std::string path = "cli_test_program.txt";
    write_file(path, "5 2\n1 2\n0\n0 0 1\n1 3 2\n2 5 0\n");

    CliResult result = run_file(path, false);
    REQUIRE(result.code == 0);
    REQUIRE(contains(result.output, "Program executed successfully"));
    REQUIRE(contains(result.output, "Tape:  0 0 1 0 0"));
    REQUIRE_FALSE(contains(result.output, "Command line: 0"));

    CliResult logged = run_file(path, true);
    REQUIRE(contains(logged.output, "Command line: 0"));
    REQUIRE(contains(logged.output, "Command line: 2"));
    std::remove(path.c_str());
}

TEST_CASE("Cli: broken or missing file gives an error")
{
    CliResult missing = run_file("no_such_file.txt", false);
    REQUIRE(missing.code != 0);
    REQUIRE(contains(missing.errors, "Не удалось прочитать файл"));

    const std::string path = "cli_test_broken.txt";
    write_file(path, "5 2\n1 2\n0\n0 9 1\n");
    CliResult broken = run_file(path, false);
    REQUIRE(broken.code != 0);
    REQUIRE(contains(broken.errors, "Неверный формат файла"));
    std::remove(path.c_str());
}

TEST_CASE("Cli: rules can be listed and removed")
{
    CliResult result = run_cli("2\n5\n0\n2\n5\n3\n1\n9\n8\n5\n8\n5\n9\n0\n0\n0\n");
    REQUIRE(contains(result.output, "5: 3 1\n"));
    REQUIRE(contains(result.output, "Правило удалено"));
    REQUIRE(contains(result.errors, "Правило на строке 5 не найдено"));
}

TEST_CASE("Cli: rectangle intersection and inequality")
{
    CliResult result = run_cli(
        "1\n0 0 4 4\n"
        "13\n2 2 6 6\n"
        "12\n1 1 3 3\n"
        "15\n1 1 3 3\n"
        "0\n0\n");
    REQUIRE(contains(result.output, "Right top: (4, 4)"));
    REQUIRE(contains(result.output, "Left bottom: (1, 1)"));
    REQUIRE(contains(result.output, "Равны"));

    CliResult different = run_cli("1\n0 0 1 1\n15\n5 5 6 6\n0\n0\n");
    REQUIRE(contains(different.output, "Не равны"));
}

TEST_CASE("Cli: post machines comparison")
{
    CliResult result = run_cli("2\n5\n2\n6\n5\n2\n7\n5\n3\n0\n0\n");
    REQUIRE(contains(result.output, "Вторая машина:"));
    REQUIRE(contains(result.output, "Равны"));
    REQUIRE(contains(result.output, "Не равны"));
}

TEST_CASE("Cli: wrong tape input and unknown post machine item")
{
    CliResult result = run_cli("2\n5\n2\n4\nabc\n42\n0\n0\n");
    REQUIRE(contains(result.errors, "Неверный ввод"));
    REQUIRE(contains(result.output, "Неизвестный пункт меню"));
}

TEST_CASE("Cli: input ends unexpectedly")
{
    CliResult result = run_cli("1\n");
    REQUIRE(result.code == 0);
}

TEST_CASE("Cli: endless program is interrupted")
{
    CliResult result = run_cli("2\n5\n2\n2\n0\n0\n0\n5\n0\n0\n0\n0\n");
    REQUIRE(contains(result.errors, "не остановилась за 10000 шагов"));
    REQUIRE_FALSE(contains(result.output, "Program executed successfully"));
    REQUIRE(contains(result.output, "Tape:"));

    const std::string path = "cli_test_endless.txt";
    write_file(path, "5 2\n0\n0\n0 2 1\n1 3 0\n");
    CliResult from_file = run_file(path, false);
    REQUIRE(from_file.code == 0);
    REQUIRE(contains(from_file.errors, "не остановилась"));
    std::remove(path.c_str());
}

TEST_CASE("Cli: postfix operators show the old value")
{
    CliResult result = run_cli("1\n0 0 2 2\n7\n9\n0\n0\n");
    REQUIRE(contains(result.output, "Возвращено (значение до изменения):\nLeft bottom: (0, 0)"));
    REQUIRE(contains(result.output, "Right top: (2, 2)\nСтало:\nLeft bottom: (0, 0)\nLeft top: (0, 3)"));
    REQUIRE(contains(result.output, "Right top: (3, 3)\nСтало:\nLeft bottom: (0, 0)\nLeft top: (0, 2)"));
}
