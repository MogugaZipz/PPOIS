#pragma once

#include <iosfwd>
#include <string>
#include <vector>

#include "graph/Graph.h"

namespace app
{

/**
 * @brief Консольное меню лабораторной работы №4.
 *
 * Только ввод-вывод: сортировки и граф живут в доменных шаблонах.
 * Раздел 1 — демонстрация librarySort и spreadSort на массивах,
 * векторах и объектах Song; раздел 2 — интерактивный редактор
 * Graph<int> со всеми группами итераторов.
 */
class ConsoleMenu
{
public:
    ConsoleMenu(std::istream& in, std::ostream& out, graph::Graph<int>& graph);

    /** @brief Главный цикл: читает команды до «exit». */
    void run();

private:
    void handleCommand(const std::string& line);
    void showHelp();

    void doLibrarySortArray();
    void doSpreadSortArray();
    void doLibrarySortVector();
    void doSpreadSortVector();
    void doSongSortDemo();

    void doAddVertex(const std::string& argument);
    void doAddEdge(const std::string& argument);
    void doRemoveVertex(const std::string& argument);
    void doRemoveEdge(const std::string& argument);
    void doHasVertex(const std::string& argument);
    void doHasEdge(const std::string& argument);
    void doCounts();
    void doDegrees(const std::string& argument);
    void doEdgeDegree(const std::string& argument);
    void doListVertices();
    void doListVerticesReverse();
    void doListEdges();
    void doListEdgesReverse();
    void doListIncident(const std::string& argument);
    void doListAdjacent(const std::string& argument);
    void doListAdjacentReverse(const std::string& argument);
    void doPrint();
    void doCopyDemo();
    void doEraseByIndex(const std::string& argument);

    std::vector<int> readNumbers();
    void printNumbers(const std::vector<int>& numbers);

    std::istream& in_;
    std::ostream& out_;
    graph::Graph<int>& graph_;
};

}
