#include "ConsoleMenu.h"

#include <memory>
#include <sstream>

#include "demo/Song.h"
#include "sorting/LibrarySort.h"
#include "sorting/SpreadSort.h"

namespace app
{

namespace
{

std::string commandOf(const std::string& line)
{
    std::istringstream parser(line);
    std::string command;
    parser >> command;
    return command;
}

std::string restAfterCommand(const std::string& line)
{
    std::istringstream parser(line);
    std::string command;
    std::string rest;
    parser >> command;
    std::getline(parser, rest);
    if (!rest.empty() && rest.front() == ' ')
    {
        rest.erase(0, 1);
    }
    return rest;
}

int parseVertex(const std::string& argument)
{
    std::istringstream parser(argument);
    int value = 0;
    parser >> value;
    return value;
}

bool parseTwoVertices(const std::string& argument, int& one, int& other)
{
    std::istringstream parser(argument);
    return static_cast<bool>(parser >> one >> other);
}

} // namespace

ConsoleMenu::ConsoleMenu(std::istream& in, std::ostream& out, graph::Graph<int>& graph)
    : in_(in),
      out_(out),
      graph_(graph)
{
}

void ConsoleMenu::run()
{
    showHelp();
    std::string line;
    while (true)
    {
        out_ << "> ";
        if (!std::getline(in_, line))
        {
            break;
        }
        if (line == "exit")
        {
            break;
        }
        if (!line.empty())
        {
            try
            {
                handleCommand(line);
            }
            catch (const graph::GraphException& error)
            {
                out_ << "Ошибка: " << error.what() << '\n';
            }
        }
    }
}

void ConsoleMenu::handleCommand(const std::string& line)
{
    const std::string command = commandOf(line);
    const std::string argument = restAfterCommand(line);
    if (command == "help")
    {
        showHelp();
    }
    else if (command == "library")
    {
        doLibrarySortArray();
    }
    else if (command == "spread")
    {
        doSpreadSortArray();
    }
    else if (command == "libraryvec")
    {
        doLibrarySortVector();
    }
    else if (command == "spreadvec")
    {
        doSpreadSortVector();
    }
    else if (command == "songs")
    {
        doSongSortDemo();
    }
    else if (command == "addv")
    {
        doAddVertex(argument);
    }
    else if (command == "adde")
    {
        doAddEdge(argument);
    }
    else if (command == "rmv")
    {
        doRemoveVertex(argument);
    }
    else if (command == "rme")
    {
        doRemoveEdge(argument);
    }
    else if (command == "hasv")
    {
        doHasVertex(argument);
    }
    else if (command == "hase")
    {
        doHasEdge(argument);
    }
    else if (command == "counts")
    {
        doCounts();
    }
    else if (command == "degrees")
    {
        doDegrees(argument);
    }
    else if (command == "edeg")
    {
        doEdgeDegree(argument);
    }
    else if (command == "list")
    {
        doListVertices();
    }
    else if (command == "rlist")
    {
        doListVerticesReverse();
    }
    else if (command == "edges")
    {
        doListEdges();
    }
    else if (command == "redges")
    {
        doListEdgesReverse();
    }
    else if (command == "incident")
    {
        doListIncident(argument);
    }
    else if (command == "adjacent")
    {
        doListAdjacent(argument);
    }
    else if (command == "radjacent")
    {
        doListAdjacentReverse(argument);
    }
    else if (command == "print")
    {
        doPrint();
    }
    else if (command == "copy")
    {
        doCopyDemo();
    }
    else if (command == "erasei")
    {
        doEraseByIndex(argument);
    }
    else if (command == "clear")
    {
        graph_.clear();
        out_ << "Граф очищен\n";
    }
    else
    {
        out_ << "Неизвестная команда, введите help\n";
    }
}

void ConsoleMenu::showHelp()
{
    out_ << "Команды лабораторной №4 (обобщённое программирование):\n"
         << "Сортировки:\n"
         << "  library         — library sort массива введённых чисел\n"
         << "  spread          — spreadsort массива введённых чисел\n"
         << "  libraryvec      — library sort std::vector<int>\n"
         << "  spreadvec       — spreadsort std::vector<int>\n"
         << "  songs           — сортировка объектов Song с компараторами\n"
         << "Граф (неориентированный, значения вершин — целые числа):\n"
         << "  addv <v>        — добавить вершину\n"
         << "  adde <a> <b>    — добавить ребро a -- b\n"
         << "  rmv <v>         — удалить вершину\n"
         << "  rme <a> <b>     — удалить ребро a -- b\n"
         << "  hasv <v>        — есть ли вершина\n"
         << "  hase <a> <b>    — есть ли ребро\n"
         << "  counts          — число вершин и рёбер\n"
         << "  degrees <v>     — степень вершины\n"
         << "  edeg <a> <b>    — степень ребра\n"
         << "  list            — вершины в порядке добавления\n"
         << "  rlist           — вершины в обратном порядке\n"
         << "  edges           — рёбра в порядке добавления\n"
         << "  redges          — рёбра в обратном порядке\n"
         << "  incident <v>    — рёбра, инцидентные вершине\n"
         << "  adjacent <v>    — смежные вершины\n"
         << "  radjacent <v>   — смежные вершины в обратном порядке\n"
         << "  print           — текстовое представление графа\n"
         << "  copy            — копирование через operator= и сравнение\n"
         << "  erasei <n>      — удалить n-ю вершину по итератору\n"
         << "  clear           — очистить граф\n"
         << "  help            — этот список\n"
         << "  exit            — выход\n";
}

void ConsoleMenu::doLibrarySortArray()
{
    const std::vector<int> numbers = readNumbers();
    if (numbers.empty())
    {
        out_ << "Пустой ввод\n";
        return;
    }
    const std::unique_ptr<int[]> array(new int[numbers.size()]);
    std::copy(numbers.begin(), numbers.end(), array.get());
    sorting::librarySort(array.get(), array.get() + numbers.size());
    out_ << "Отсортированный массив: ";
    for (std::size_t index = 0; index < numbers.size(); ++index)
    {
        out_ << array[index] << ' ';
    }
    out_ << '\n';
}

void ConsoleMenu::doSpreadSortArray()
{
    const std::vector<int> numbers = readNumbers();
    if (numbers.empty())
    {
        out_ << "Пустой ввод\n";
        return;
    }
    const std::unique_ptr<int[]> array(new int[numbers.size()]);
    std::copy(numbers.begin(), numbers.end(), array.get());
    sorting::spreadSort(array.get(), array.get() + numbers.size());
    out_ << "Отсортированный массив: ";
    for (std::size_t index = 0; index < numbers.size(); ++index)
    {
        out_ << array[index] << ' ';
    }
    out_ << '\n';
}

void ConsoleMenu::doLibrarySortVector()
{
    std::vector<int> numbers = readNumbers();
    if (numbers.empty())
    {
        out_ << "Пустой ввод\n";
        return;
    }
    sorting::librarySort(numbers.begin(), numbers.end());
    out_ << "Отсортированный vector: ";
    printNumbers(numbers);
}

void ConsoleMenu::doSpreadSortVector()
{
    std::vector<int> numbers = readNumbers();
    if (numbers.empty())
    {
        out_ << "Пустой ввод\n";
        return;
    }
    sorting::spreadSort(numbers.begin(), numbers.end());
    out_ << "Отсортированный vector: ";
    printNumbers(numbers);
}

void ConsoleMenu::doSongSortDemo()
{
    std::vector<demo::Song> songs = {
        demo::Song("Кукла колдуна", 214),
        demo::Song("Группа крови", 286),
        demo::Song("Полковнику никто не пишет", 292),
        demo::Song("Ветер зовёт", 225),
    };
    out_ << "Исходный список:\n";
    for (const demo::Song& song : songs)
    {
        out_ << "  " << song << '\n';
    }
    sorting::librarySort(songs.begin(), songs.end());
    out_ << "library sort по порядку по умолчанию (название, затем длительность):\n";
    for (const demo::Song& song : songs)
    {
        out_ << "  " << song << '\n';
    }
    sorting::librarySort(songs.begin(), songs.end(), [](const demo::Song& left, const demo::Song& right) {
        return left.durationSeconds() < right.durationSeconds();
    });
    out_ << "library sort по длительности (лямбда-компаратор):\n";
    for (const demo::Song& song : songs)
    {
        out_ << "  " << song << '\n';
    }
    sorting::spreadSort(songs.begin(), songs.end(), [](const demo::Song& left, const demo::Song& right) {
        return left.durationSeconds() > right.durationSeconds();
    });
    out_ << "spreadsort по убыванию длительности (лямбда-компаратор):\n";
    for (const demo::Song& song : songs)
    {
        out_ << "  " << song << '\n';
    }
}

void ConsoleMenu::doAddVertex(const std::string& argument)
{
    graph_.addVertex(parseVertex(argument));
    out_ << "Вершина добавлена\n";
}

void ConsoleMenu::doAddEdge(const std::string& argument)
{
    int one = 0;
    int other = 0;
    if (!parseTwoVertices(argument, one, other))
    {
        out_ << "Использование: adde <a> <b>\n";
        return;
    }
    graph_.addEdge(one, other);
    out_ << "Ребро добавлено\n";
}

void ConsoleMenu::doRemoveVertex(const std::string& argument)
{
    graph_.removeVertex(parseVertex(argument));
    out_ << "Вершина удалена\n";
}

void ConsoleMenu::doRemoveEdge(const std::string& argument)
{
    int one = 0;
    int other = 0;
    if (!parseTwoVertices(argument, one, other))
    {
        out_ << "Использование: rme <a> <b>\n";
        return;
    }
    graph_.removeEdge(one, other);
    out_ << "Ребро удалено\n";
}

void ConsoleMenu::doHasVertex(const std::string& argument)
{
    out_ << (graph_.containsVertex(parseVertex(argument)) ? "вершина есть" : "вершины нет") << '\n';
}

void ConsoleMenu::doHasEdge(const std::string& argument)
{
    int one = 0;
    int other = 0;
    if (!parseTwoVertices(argument, one, other))
    {
        out_ << "Использование: hase <a> <b>\n";
        return;
    }
    out_ << (graph_.containsEdge(one, other) ? "ребро есть" : "ребра нет") << '\n';
}

void ConsoleMenu::doCounts()
{
    out_ << "Вершин: " << graph_.vertexCount() << ", рёбер: " << graph_.edgeCount()
         << ", пустой: " << (graph_.empty() ? "да" : "нет") << '\n';
}

void ConsoleMenu::doDegrees(const std::string& argument)
{
    out_ << "Степень вершины: " << graph_.degree(parseVertex(argument)) << '\n';
}

void ConsoleMenu::doEdgeDegree(const std::string& argument)
{
    int one = 0;
    int other = 0;
    if (!parseTwoVertices(argument, one, other))
    {
        out_ << "Использование: edeg <a> <b>\n";
        return;
    }
    out_ << "Степень ребра: " << graph_.edgeDegree(one, other) << '\n';
}

void ConsoleMenu::doListVertices()
{
    out_ << "Вершины: ";
    for (auto it = graph_.cVerticesBegin(); it != graph_.cVerticesEnd(); ++it)
    {
        out_ << *it << ' ';
    }
    out_ << '\n';
}

void ConsoleMenu::doListVerticesReverse()
{
    out_ << "Вершины в обратном порядке: ";
    for (auto it = graph_.crVerticesBegin(); it != graph_.crVerticesEnd(); ++it)
    {
        out_ << *it << ' ';
    }
    out_ << '\n';
}

void ConsoleMenu::doListEdges()
{
    out_ << "Рёбра: ";
    for (auto it = graph_.cEdgesBegin(); it != graph_.cEdgesEnd(); ++it)
    {
        out_ << '(' << *it << ") ";
    }
    out_ << '\n';
}

void ConsoleMenu::doListEdgesReverse()
{
    out_ << "Рёбра в обратном порядке: ";
    for (auto it = graph_.crEdgesBegin(); it != graph_.crEdgesEnd(); ++it)
    {
        out_ << '(' << *it << ") ";
    }
    out_ << '\n';
}

void ConsoleMenu::doListIncident(const std::string& argument)
{
    const int value = parseVertex(argument);
    out_ << "Инцидентные рёбра: ";
    for (auto it = graph_.cIncidentEdgesBegin(value); it != graph_.cIncidentEdgesEnd(value); ++it)
    {
        out_ << '(' << *it << ") ";
    }
    out_ << '\n';
}

void ConsoleMenu::doListAdjacent(const std::string& argument)
{
    const int value = parseVertex(argument);
    out_ << "Смежные вершины: ";
    for (auto it = graph_.cAdjacentBegin(value); it != graph_.cAdjacentEnd(value); ++it)
    {
        out_ << *it << ' ';
    }
    out_ << '\n';
}

void ConsoleMenu::doListAdjacentReverse(const std::string& argument)
{
    const int value = parseVertex(argument);
    out_ << "Смежные вершины в обратном порядке: ";
    for (auto it = graph_.crAdjacentBegin(value); it != graph_.crAdjacentEnd(value); ++it)
    {
        out_ << *it << ' ';
    }
    out_ << '\n';
}

void ConsoleMenu::doPrint()
{
    out_ << graph_ << '\n';
}

void ConsoleMenu::doCopyDemo()
{
    graph::Graph<int> copy;
    copy = graph_;
    copy.addVertex(1000);
    out_ << "Копия создана через operator= и дополнена вершиной 1000\n";
    out_ << "Копия равна оригиналу: " << (copy == graph_ ? "да" : "нет") << '\n';
    out_ << "Оригинал меньше изменённой копии: " << (graph_ < copy ? "да" : "нет") << '\n';
    out_ << "Вершин в оригинале не изменилось: " << graph_.vertexCount() << '\n';
}

void ConsoleMenu::doEraseByIndex(const std::string& argument)
{
    std::istringstream parser(argument);
    std::size_t index = 0;
    if (!(parser >> index))
    {
        out_ << "Использование: erasei <номер>\n";
        return;
    }
    auto position = graph_.verticesBegin();
    for (std::size_t step = 0; step < index; ++step)
    {
        if (position == graph_.verticesEnd())
        {
            break;
        }
        ++position;
    }
    if (position == graph_.verticesEnd())
    {
        out_ << "Индекс за пределами списка вершин\n";
        return;
    }
    graph_.eraseVertex(position);
    out_ << "Вершина удалена по итератору\n";
    doListVertices();
}

std::vector<int> ConsoleMenu::readNumbers()
{
    out_ << "Введите числа через пробел (пустая строка — конец): ";
    std::string line;
    std::getline(in_, line);
    std::istringstream parser(line);
    std::vector<int> numbers;
    int value = 0;
    while (parser >> value)
    {
        numbers.push_back(value);
    }
    return numbers;
}

void ConsoleMenu::printNumbers(const std::vector<int>& numbers)
{
    for (const int value : numbers)
    {
        out_ << value << ' ';
    }
    out_ << '\n';
}

}
