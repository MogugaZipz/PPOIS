#include<post_machine.h>
#include <algorithm>


PostMachine::void check_and_resize_tape()
{
    if(head < 0)
    {
        int diff = -head;
        tape.insert(tape.begin(), diff, 0);
        head = 0;

    }
    else if(head >= static_cast<int>(tape.size()))
    {
        int diff = head - tape.size() + 1;
        tape.insert(tape.end(), diff, 0);
    }
}


PostMachine::PostMachine(int tape_size, int start_posstd::ostream& out_stream, std::ostream& err_stream) 
    : out(out_stream), err(err_stream)
{
    tape.resize(tape_size, 0);
    head = start_pos;
}


PostMachine::void load_program(std::map<int, Command>& prog)
{
    program = prog;
}


PostMachine::void set_values(std::vector<int>& positions)
{
    for(int pos : positions)
    {
        if(pos >= 0 && pos < static_cast<int>(tape.size()))
        {
            tape[pos] = 1;
        }
    }
}


std::ostream& operator<<(PostMachine machine) const;
{
    int start = std::max(0, machine.head - 10);
    int end = std::min(machine.head + 11, static_cast<int>(machine.tape.size));

    out << "\nTape:  ";

    for(int i = start; i < end; i++)
    {
        out << machine.tape[i] << " ";
    }

    out << "\nHead:  ";

    for(int i = start; i < machine.head; i++)
    {
        out << "  ";
    }
    
    out << "^\n";
}

std::istream& operator>>(std::istream& is, PostMachine machine)
{
    int count = 0;

    if(is >> count)
    {
        std::vector<int> positions(count);
        for(int i = 0; i < count; i++)
        {
            if(!is >> positions[i])
            {
                machine.err << "Incorect input";
                return is;
            }
        }

        machine.set_values(positions);
    }
    return is;
}

bool PostMachine::operator==(const PostMachine& other) const
{
    return(this->head == other.head) && (this->tape == other);
}

bool PostMachine::operator!=(const PostMachine& other) const
{
    return !*(  this==other);
}

PostMachine::void run(int start_pos, bool debug)
{
    int current_pos = start_pos;

    while(true)
    {
        if(program.find(current_pos) == program.end())
        {
            std::cerr << "Command on line " << current_pos << " not found\n";
            break;
        }

        const Command& cmd = program[current_pos];

        if(debug)
        {
            std::out << this*;
        }

        switch(cmd.type)
        {
            case CommandType::MARK:
                tape[head] = 1;
                current_pos = cmd.next1;
                break;

            case CommandType::ERASE:
                tape[head] = 0;
                current_pos = cmd.next1;
                break;

            case CommandType::LEFT:
                head -= 1;
                current_pos = cmd.next1;
                break;

            case CommandType::RIGHT:
                head += 1;
                current_pos = cmd.next1;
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
                break;

            case CommandType::STOP:
                out << "Program executed succesfully";
                if(!debug)
                {
                    out << this*;
                }
                return;
            
        }
    }

}