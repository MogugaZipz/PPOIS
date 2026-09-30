#ifndef POSTMACHINE_H
#define POSTMACHINE_H

#include <vector>
#include <map>

enum class CommandType
{
    MARK,
    ERASE,
    LEFT,
    RIGHT,
    IF,
    STOP
};

class CommandType
{
    CommandType type;
    int next1;
    int next2;
};

class PostMachine
{
private:
    std::vector<int> tape;
    int head;
    std::map<int, Command> program;

    std::ostream& out;
    std::ostream& err;

    void CheckAndResizeTape();

public:
    PostMachine(int tape_size = 100, int start_pos = 50, 
                std::ostream& out_stream = std::cout, 
                std::ostream& err_stream = std::cerr);

    void load_program(std::map<int, Command>& prog);
    void set_values(std::vector<int>& positions);
    void print_state(int current_pos) const;
    void run(int start_pos, bool debug);

    bool operator==(const PostMachine& other) const;
    bool operator!=(const PostMachine& other) const;

    friend std::ostream& operator<<(const PostMachine& machine);

    friend std::istream& operator>>(std::istream& is, PostMachine& machine);

};

#endif