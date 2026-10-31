#include "post_machine.h"
#include <algorithm>
#include <stdexcept>
#include <string>

namespace
{

const int VISIBLE_RADIUS = 10;
const int MAX_COMMAND_TYPE = static_cast<int>(CommandType::STOP);
const int EMPTY_CELL = 0;
const int MARKED_CELL = 1;
const int LEFT_OFFSET = -1;
const int RIGHT_OFFSET = 1;

}

Command::Command(CommandType type, int next1, int next2)
    : type(type), next1(next1), next2(next2)
{
}

std::istream& operator>>(std::istream& in, Command& command)
{
    int type_value = 0;
    int next1 = 0;
    int next2 = 0;
    if(!(in >> type_value >> next1))
    {
        return in;
    }
    if(type_value < 0 || type_value > MAX_COMMAND_TYPE)
    {
        in.setstate(std::ios::failbit);
        return in;
    }

    CommandType type = static_cast<CommandType>(type_value);
    if(type == CommandType::IF && !(in >> next2))
    {
        return in;
    }
    command = Command(type, next1, next2);
    return in;
}

std::ostream& operator<<(std::ostream& out, const Command& command)
{
    out << static_cast<int>(command.type) << " " << command.next1;
    if(command.type == CommandType::IF)
    {
        out << " " << command.next2;
    }
    return out;
}

void PostMachine::check_and_resize_tape()
{
    if(head < 0)
    {
        tape.insert(tape.begin(), -head, EMPTY_CELL);
        head = 0;
    }
    else if(head >= static_cast<int>(tape.size()))
    {
        tape.resize(head + 1, EMPTY_CELL);
    }
}

void PostMachine::move_head(int offset)
{
    head += offset;
    check_and_resize_tape();
}

PostMachine::PostMachine(int tape_size, int start_pos)
    : head(start_pos)
{
    tape.resize(std::max(tape_size, 0), EMPTY_CELL);
    check_and_resize_tape();
}

void PostMachine::load_program(const std::map<int, Command>& prog)
{
    program = prog;
}

void PostMachine::set_command(int line, const Command& command)
{
    program[line] = command;
}

bool PostMachine::remove_command(int line)
{
    return program.erase(line) > 0;
}

const std::map<int, Command>& PostMachine::get_program() const
{
    return program;
}

bool PostMachine::load_program(std::istream& in)
{
    std::map<int, Command> loaded;
    int line = 0;
    Command command;
    while(in >> line)
    {
        if(!(in >> command))
        {
            return false;
        }
        loaded[line] = command;
    }
    if(!in.eof())
    {
        return false;
    }
    program = loaded;
    return true;
}

void PostMachine::set_values(const std::vector<int>& positions)
{
    for(int pos : positions)
    {
        if(pos >= 0 && pos < static_cast<int>(tape.size()))
        {
            tape[pos] = MARKED_CELL;
        }
    }
}

std::ostream& operator<<(std::ostream& os, const PostMachine& machine)
{
    int start = std::max(0, machine.head - VISIBLE_RADIUS);
    int end = std::min(machine.head + VISIBLE_RADIUS + 1, static_cast<int>(machine.tape.size()));

    os << "\nTape:  ";
    for(int i = start; i < end; i++)
    {
        os << machine.tape[i] << " ";
    }

    os << "\nHead:  ";
    for(int i = start; i < machine.head; i++)
    {
        os << "  ";
    }
    os << "^\n";
    return os;
}

std::istream& operator>>(std::istream& is, PostMachine& machine)
{
    int count = 0;
    if(!(is >> count) || count < 0)
    {
        return is;
    }

    std::vector<int> positions(count);
    for(int& pos : positions)
    {
        if(!(is >> pos))
        {
            return is;
        }
    }
    machine.set_values(positions);
    return is;
}

bool PostMachine::operator==(const PostMachine& other) const
{
    return head == other.head && tape == other.tape;
}

bool PostMachine::operator!=(const PostMachine& other) const
{
    return !(*this == other);
}

const Command& PostMachine::find_command(int line) const
{
    std::map<int, Command>::const_iterator found = program.find(line);
    if(found == program.end())
    {
        throw std::out_of_range("Command on line " + std::to_string(line) + " not found");
    }
    return found->second;
}

void PostMachine::apply_action(CommandType type)
{
    if(type == CommandType::MARK)
    {
        tape[head] = MARKED_CELL;
    }
    else if(type == CommandType::ERASE)
    {
        tape[head] = EMPTY_CELL;
    }
    else if(type == CommandType::LEFT)
    {
        move_head(LEFT_OFFSET);
    }
    else if(type == CommandType::RIGHT)
    {
        move_head(RIGHT_OFFSET);
    }
}

bool PostMachine::step(int& current_pos)
{
    const Command& command = find_command(current_pos);
    if(command.type == CommandType::STOP)
    {
        return false;
    }

    if(command.type == CommandType::IF)
    {
        bool cell_is_empty = tape[head] == EMPTY_CELL;
        current_pos = cell_is_empty ? command.next1 : command.next2;
        return true;
    }

    apply_action(command.type);
    current_pos = command.next1;
    return true;
}

bool PostMachine::run(int start_pos, int step_limit)
{
    int current_pos = start_pos;
    for(int steps = 0; steps < step_limit; steps++)
    {
        if(!step(current_pos))
        {
            return true;
        }
    }
    return false;
}
