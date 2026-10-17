#include "post_machine.h"
#include <algorithm>
#include <stdexcept>
#include <string>

namespace
{

const int VISIBLE_RADIUS = 10;
const int MAX_COMMAND_TYPE = 5;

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

void PostMachine::check_and_resize_tape()
{
    if(head < 0)
    {
        tape.insert(tape.begin(), -head, 0);
        head = 0;
    }
    else if(head >= static_cast<int>(tape.size()))
    {
        tape.resize(head + 1, 0);
    }
}

PostMachine::PostMachine(int tape_size, int start_pos)
    : head(start_pos)
{
    tape.resize(std::max(tape_size, 0), 0);
    check_and_resize_tape();
}

void PostMachine::load_program(const std::map<int, Command>& prog)
{
    program = prog;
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
            tape[pos] = 1;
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

bool PostMachine::step(int& current_pos)
{
    std::map<int, Command>::const_iterator found = program.find(current_pos);
    if(found == program.end())
    {
        throw std::out_of_range("Command on line " + std::to_string(current_pos) + " not found");
    }

    const Command& cmd = found->second;
    switch(cmd.type)
    {
        case CommandType::MARK:
            tape[head] = 1;
            break;

        case CommandType::ERASE:
            tape[head] = 0;
            break;

        case CommandType::LEFT:
            head--;
            check_and_resize_tape();
            break;

        case CommandType::RIGHT:
            head++;
            check_and_resize_tape();
            break;

        case CommandType::IF:
            if(tape[head] == 0)
            {
                current_pos = cmd.next1;
            }
            else
            {
                current_pos = cmd.next2;
            }
            return true;

        case CommandType::STOP:
            return false;
    }
    current_pos = cmd.next1;
    return true;
}

void PostMachine::run(int start_pos)
{
    int current_pos = start_pos;
    while(step(current_pos))
    {
    }
}
