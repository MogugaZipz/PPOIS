#pragma once

#include <stdexcept>
#include <string>

namespace graph
{

/**
 * @brief Базовое исключение контейнера графа.
 *
 * От него наследуются все специализированные исключения контейнера.
 */
class GraphException : public std::runtime_error
{
public:
    explicit GraphException(const std::string& message);
};

/**
 * @brief Некорректные данные: петли, отрицательные величины, неверные форматы.
 */
class InvalidDataException : public GraphException
{
public:
    explicit InvalidDataException(const std::string& message);
};

/**
 * @brief Добавление уже существующей вершины.
 */
class DuplicateVertexException : public GraphException
{
public:
    explicit DuplicateVertexException(const std::string& message);
};

/**
 * @brief Добавление уже существующего ребра.
 */
class DuplicateEdgeException : public GraphException
{
public:
    explicit DuplicateEdgeException(const std::string& message);
};

/**
 * @brief Обращение к отсутствующей вершине.
 */
class VertexNotFoundException : public GraphException
{
public:
    explicit VertexNotFoundException(const std::string& message);
};

/**
 * @brief Обращение к отсутствующему ребру.
 */
class EdgeNotFoundException : public GraphException
{
public:
    explicit EdgeNotFoundException(const std::string& message);
};

/**
 * @brief Операция с итератором за пределами допустимого диапазона.
 */
class IteratorException : public GraphException
{
public:
    explicit IteratorException(const std::string& message);
};

}
