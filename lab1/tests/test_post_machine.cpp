#include <map>
#include <sstream>
#include <stdexcept>
#include "catch.hpp"
#include "PostMachine/post_machine.h"

TEST_CASE("Command: construction and input")
{
    Command defaults;
    REQUIRE(defaults.type == CommandType::STOP);

    Command command;
    std::istringstream input("4 7 9");
    input >> command;
    REQUIRE(command.type == CommandType::IF);
    REQUIRE(command.next1 == 7);
    REQUIRE(command.next2 == 9);

    std::istringstream simple("0 5");
    simple >> command;
    REQUIRE(command.type == CommandType::MARK);
    REQUIRE(command.next1 == 5);
}

TEST_CASE("Command: invalid input")
{
    Command command(CommandType::MARK, 1, 2);

    std::istringstream bad_type("9 1");
    REQUIRE_FALSE(bad_type >> command);

    std::istringstream empty("");
    REQUIRE_FALSE(empty >> command);

    std::istringstream missing_second("4 1");
    REQUIRE_FALSE(missing_second >> command);

    REQUIRE(command.type == CommandType::MARK);
}

TEST_CASE("PostMachine: tape is resized when head leaves it")
{
    PostMachine machine(2, -3);
    std::ostringstream output;
    output << machine;
    REQUIRE(output.str().find("Tape:  0 0 0 ") != std::string::npos);

    PostMachine far_right(2, 5);
    PostMachine same(2, 5);
    REQUIRE(far_right == same);
}

TEST_CASE("PostMachine: set_values ignores positions outside of the tape")
{
    PostMachine machine(3, 0);
    machine.set_values({1, 10, -1});

    PostMachine expected(3, 0);
    REQUIRE(machine != expected);

    expected.set_values({1});
    REQUIRE(machine == expected);
}

TEST_CASE("PostMachine: run executes all command types")
{
    PostMachine machine(5, 2);
    std::map<int, Command> program;
    program[0] = Command(CommandType::MARK, 1);
    program[1] = Command(CommandType::RIGHT, 2);
    program[2] = Command(CommandType::MARK, 3);
    program[3] = Command(CommandType::LEFT, 4);
    program[4] = Command(CommandType::ERASE, 5);
    program[5] = Command(CommandType::STOP);
    machine.load_program(program);

    machine.run(0);

    PostMachine expected(5, 2);
    expected.set_values({3});
    REQUIRE(machine == expected);
}

TEST_CASE("PostMachine: IF follows both branches")
{
    std::map<int, Command> program;
    program[0] = Command(CommandType::IF, 1, 2);
    program[1] = Command(CommandType::MARK, 3);
    program[2] = Command(CommandType::ERASE, 3);
    program[3] = Command(CommandType::STOP);

    PostMachine empty_cell(3, 1);
    empty_cell.load_program(program);
    empty_cell.run(0);
    PostMachine marked_expected(3, 1);
    marked_expected.set_values({1});
    REQUIRE(empty_cell == marked_expected);

    PostMachine marked_cell(3, 1);
    marked_cell.set_values({1});
    marked_cell.load_program(program);
    marked_cell.run(0);
    REQUIRE(marked_cell == PostMachine(3, 1));
}

TEST_CASE("PostMachine: step moves to the next line")
{
    PostMachine machine(3, 1);
    std::map<int, Command> program;
    program[4] = Command(CommandType::MARK, 8);
    program[8] = Command(CommandType::STOP);
    machine.load_program(program);

    int line = 4;
    REQUIRE(machine.step(line));
    REQUIRE(line == 8);
    REQUIRE_FALSE(machine.step(line));
}

TEST_CASE("PostMachine: rules can be viewed and removed")
{
    PostMachine machine(3, 1);
    std::map<int, Command> program;
    program[0] = Command(CommandType::MARK, 1);
    program[1] = Command(CommandType::STOP);
    machine.load_program(program);

    REQUIRE(machine.get_program().size() == 2);
    REQUIRE(machine.remove_command(0));
    REQUIRE_FALSE(machine.remove_command(0));
    REQUIRE(machine.get_program().size() == 1);
    REQUIRE(machine.get_program().count(1) == 1);
}

TEST_CASE("PostMachine: missing command throws")
{
    PostMachine machine(3, 1);
    int line = 42;
    REQUIRE_THROWS_AS(machine.step(line), std::out_of_range);
    REQUIRE_THROWS_AS(machine.run(42), std::out_of_range);
}

TEST_CASE("PostMachine: program is loaded from stream")
{
    PostMachine machine(3, 1);
    std::istringstream good("0 0 1\n1 5 0\n");
    REQUIRE(machine.load_program(good));
    machine.run(0);

    PostMachine expected(3, 1);
    expected.set_values({1});
    REQUIRE(machine == expected);

    std::istringstream bad("0 0 1\n1 9 0\n");
    REQUIRE_FALSE(machine.load_program(bad));

    std::istringstream incomplete("0 4 1");
    REQUIRE_FALSE(machine.load_program(incomplete));
}

TEST_CASE("PostMachine: tape input and output")
{
    PostMachine machine(5, 2);
    std::istringstream input("2 0 4");
    input >> machine;

    PostMachine expected(5, 2);
    expected.set_values({0, 4});
    REQUIRE(machine == expected);

    std::ostringstream output;
    output << machine;
    REQUIRE(output.str() == "\nTape:  1 0 0 0 1 \nHead:      ^\n");
}

TEST_CASE("Command: output can be read back")
{
    Command condition(CommandType::IF, 2, 3);
    std::ostringstream output;
    output << condition;
    REQUIRE(output.str() == "4 2 3");

    Command copy;
    std::istringstream input(output.str());
    input >> copy;
    REQUIRE(copy.type == CommandType::IF);
    REQUIRE(copy.next1 == 2);
    REQUIRE(copy.next2 == 3);

    std::ostringstream right_output;
    right_output << Command(CommandType::RIGHT, 7);
    REQUIRE(right_output.str() == "3 7");
}

TEST_CASE("PostMachine: set_command adds and replaces rules")
{
    PostMachine machine(3, 1);
    machine.set_command(0, Command(CommandType::MARK, 1));
    machine.set_command(1, Command(CommandType::STOP));
    REQUIRE(machine.get_program().size() == 2);

    machine.set_command(0, Command(CommandType::ERASE, 1));
    REQUIRE(machine.get_program().at(0).type == CommandType::ERASE);
}

TEST_CASE("PostMachine: copy is deep")
{
    PostMachine original(3, 1);
    original.set_command(0, Command(CommandType::MARK, 1));
    original.set_command(1, Command(CommandType::STOP));

    PostMachine copy(original);
    REQUIRE(copy == original);
    copy.run(0);
    REQUIRE(copy != original);

    PostMachine assigned;
    assigned = original;
    REQUIRE(assigned == original);
    REQUIRE(assigned.get_program().size() == 2);
}

TEST_CASE("PostMachine: broken input is rejected")
{
    PostMachine machine(5, 2);
    machine.set_command(0, Command(CommandType::STOP));

    std::istringstream program_input("0 0 1\nabc");
    REQUIRE_FALSE(machine.load_program(program_input));
    REQUIRE(machine.get_program().size() == 1);

    std::istringstream tape_input("3 1 abc");
    tape_input >> machine;
    REQUIRE(tape_input.fail());
    REQUIRE(machine == PostMachine(5, 2));
}

TEST_CASE("PostMachine: endless program is stopped by the step limit")
{
    PostMachine machine(3, 1);
    machine.set_command(0, Command(CommandType::MARK, 0));
    REQUIRE_FALSE(machine.run(0, 50));
    REQUIRE_FALSE(machine.run(0));

    machine.set_command(0, Command(CommandType::STOP));
    REQUIRE(machine.run(0));
}
