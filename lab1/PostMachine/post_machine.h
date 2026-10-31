#ifndef POSTMACHINE_H
#define POSTMACHINE_H

#include <iostream>
#include <vector>
#include <map>

/// Тип команды машины Поста.
enum class CommandType
{
    MARK,  ///< Отметить ячейку под головкой
    ERASE, ///< Стереть метку
    LEFT,  ///< Сдвинуть головку влево
    RIGHT, ///< Сдвинуть головку вправо
    IF,    ///< Условный переход: next1, если ячейка пуста, иначе next2
    STOP   ///< Остановить программу
};

/**
 * @brief Одна команда программы машины Поста.
 */
class Command
{
public:
    /// Создаёт команду; по умолчанию STOP.
    Command(CommandType type = CommandType::STOP, int next1 = 0, int next2 = 0);

    CommandType type; ///< Тип команды
    int next1;        ///< Следующая строка (для IF — если ячейка пуста)
    int next2;        ///< Следующая строка для IF, если ячейка отмечена

    /**
     * @brief Читает команду: номер типа (0-5), next1 и, для IF, next2.
     * При неизвестном типе устанавливает failbit.
     */
    friend std::istream& operator>>(std::istream& in, Command& command);

    /// Пишет команду в том же формате, в котором её читает operator>>.
    friend std::ostream& operator<<(std::ostream& out, const Command& command);
};

/**
 * @brief Машина Поста: бесконечная в обе стороны лента, головка и программа.
 *
 * Лента автоматически расширяется, когда головка выходит за её пределы.
 * Вывод и ввод выполняются только через потоки, переданные снаружи.
 */
class PostMachine
{
private:
    std::vector<int> tape;
    int head;
    std::map<int, Command> program;

    void check_and_resize_tape();
    void move_head(int offset);
    void apply_action(CommandType type);
    const Command& find_command(int line) const;

public:
    static constexpr int DEFAULT_TAPE_SIZE = 100;     ///< Размер ленты по умолчанию
    static constexpr int DEFAULT_HEAD_POSITION = 50;  ///< Положение головки по умолчанию
    static constexpr int DEFAULT_STEP_LIMIT = 10000;  ///< Сколько шагов выполнить, прежде чем считать программу зациклившейся

    /**
     * @brief Создаёт машину с пустой лентой.
     * @param tape_size начальный размер ленты
     * @param start_pos начальное положение головки
     */
    PostMachine(int tape_size = DEFAULT_TAPE_SIZE, int start_pos = DEFAULT_HEAD_POSITION);

    /**
     * @brief Конструктор копирования.
     * Лентой и программой владеют std::vector и std::map, они сами делают
     * глубокую копию, поэтому собственная реализация не нужна.
     */
    PostMachine(const PostMachine& other) = default;

    /// Присваивание копированием (глубокая копия ленты и программы).
    PostMachine& operator=(const PostMachine& other) = default;

    /// Заменяет программу (строка -> команда).
    void load_program(const std::map<int, Command>& prog);

    /// Добавляет правило на строку line или заменяет существующее.
    void set_command(int line, const Command& command);

    /// Удаляет правило со строки line; @return false, если такого правила не было.
    bool remove_command(int line);

    /// @return все правила программы (строка -> команда).
    const std::map<int, Command>& get_program() const;

    /**
     * @brief Загружает программу из потока до конца ввода.
     * Формат строки: номер, тип команды (0-5), next1 и, для IF, next2.
     * @return false, если формат неверный (программа при этом не меняется)
     */
    bool load_program(std::istream& in);

    /// Отмечает ячейки с указанными позициями; позиции вне ленты игнорируются.
    void set_values(const std::vector<int>& positions);

    /**
     * @brief Выполняет одну команду.
     * @param current_pos номер текущей строки; после вызова — номер следующей
     * @return false, если выполнена команда STOP
     * @throw std::out_of_range если на строке current_pos нет команды
     */
    bool step(int& current_pos);

    /**
     * @brief Выполняет программу, начиная со строки start_pos, до команды STOP.
     * @param start_pos номер первой строки
     * @param step_limit максимальное число шагов (защита от бесконечного цикла)
     * @return true, если программа дошла до STOP; false, если лимит шагов исчерпан
     * @throw std::out_of_range если программа перешла на несуществующую строку
     */
    bool run(int start_pos, int step_limit = DEFAULT_STEP_LIMIT);

    /// Машины равны, если равны ленты и положения головок.
    bool operator==(const PostMachine& other) const;
    /// Обратная операция к operator==.
    bool operator!=(const PostMachine& other) const;

    /// Выводит часть ленты вокруг головки и саму головку.
    friend std::ostream& operator<<(std::ostream& os, const PostMachine& machine);

    /// Читает количество отмечаемых ячеек и их позиции.
    friend std::istream& operator>>(std::istream& is, PostMachine& machine);
};

#endif
