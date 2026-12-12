#pragma once

#include <cstddef>
#include <functional>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

namespace sorting
{

namespace detail
{

/** @brief Порог, ниже которого библиотечная сортировка не имеет смысла. */
constexpr std::size_t kMinLibrarySortSize = 2;

/**
 * @brief Позиция последнего занятого слота, не правее заданного.
 * @param buffer Буфер со значениями.
 * @param position Граница поиска включительно.
 * @return Индекс слота или npos, если занятых слотов левее нет.
 */
template <typename Value>
std::size_t lastFilledAt(const std::vector<std::optional<Value>>& buffer, std::size_t position)
{
    while (position != static_cast<std::size_t>(-1) && !buffer[position].has_value())
    {
        position -= 1;
    }
    return position;
}

/**
 * @brief Позиция вставки: слот первого элемента, не меньшего value.
 *
 * Предикат «среди заполненных слотов не правее i есть элемент не меньше
 * value» монотонен, поэтому бинарный поиск по позициям буфера корректен.
 *
 * @param buffer Буфер со значениями.
 * @param value Вставляемое значение.
 * @param compare Компаратор порядка.
 * @return Позиция первого элемента >= value или размер буфера.
 */
template <typename Value, typename Compare>
std::size_t insertionPosition(const std::vector<std::optional<Value>>& buffer, const Value& value,
                              Compare compare)
{
    std::size_t low = 0;
    std::size_t high = buffer.size();
    while (low < high)
    {
        const std::size_t middle = low + (high - low) / 2;
        const std::size_t probe = lastFilledAt(buffer, middle);
        const bool greaterOrEqual = probe != static_cast<std::size_t>(-1)
            && !compare(*buffer[probe], value);
        if (greaterOrEqual)
        {
            high = middle;
        }
        else
        {
            low = middle + 1;
        }
    }
    return low;
}

/**
 * @brief Кладёт значение в буфер, сдвигая цепочку в ближайшую дырку.
 *
 * Сдвиг вправо двигает элементы, не меньшие value, а сдвиг влево —
 * элементы, меньшие value, поэтому порядок буфера сохраняется.
 *
 * @param buffer Буфер со значениями.
 * @param position Виртуальная позиция вставки: слот первого элемента,
 *        не меньшего value, либо ёмкость буфера, если таких нет.
 * @param value Вставляемое значение.
 */
template <typename Value>
void placeWithShift(std::vector<std::optional<Value>>& buffer, std::size_t position,
                    const Value& value)
{
    const std::size_t capacity = buffer.size();
    std::size_t rightHole = position;
    while (rightHole < capacity && buffer[rightHole].has_value())
    {
        rightHole += 1;
    }
    if (rightHole < capacity)
    {
        for (std::size_t index = rightHole; index > position; --index)
        {
            buffer[index] = std::move(buffer[index - 1]);
        }
        buffer[position] = value;
        return;
    }

    std::size_t leftHole = position - 1;
    while (leftHole != static_cast<std::size_t>(-1) && buffer[leftHole].has_value())
    {
        leftHole -= 1;
    }
    const std::size_t stop = leftHole == static_cast<std::size_t>(-1) ? position : leftHole + 1;
    for (std::size_t index = stop; index < position; ++index)
    {
        buffer[index - 1] = std::move(buffer[index]);
    }
    buffer[position - 1] = value;
}

/**
 * @brief Прореживает буфер: равномерно расставляет элементы по слотам.
 *
 * После прореживания между элементами появляются дырки для будущих
 * вставок со сдвигом на короткие расстояния.
 *
 * @param buffer Буфер со значениями.
 * @param inserted Число элементов в буфере.
 */
template <typename Value>
void rebalance(std::vector<std::optional<Value>>& buffer, std::size_t inserted)
{
    std::vector<Value> values;
    values.reserve(inserted);
    for (std::optional<Value>& slot : buffer)
    {
        if (slot.has_value())
        {
            values.push_back(std::move(*slot));
            slot.reset();
        }
    }
    for (std::size_t number = 0; number < values.size(); ++number)
    {
        const std::size_t position = number * buffer.size() / values.size();
        buffer[position] = std::move(values[number]);
    }
}

} // namespace detail

/**
 * @brief Обобщённая библиотечная сортировка (library sort).
 *
 * Сортировка вставками в массиве с пробелами: элементы живут в буфере
 * удвоенного размера, вставка делается бинарным поиском со сдвигом в
 * ближайшую дырку, а при достижении очередного порога вставленных
 * элементов буфер «прореживается» — элементы равномерно расставляются
 * по буферу, и дырки появляются заново. Амортизированная сложность
 * O(n log n); дополнительная память O(n).
 *
 * Работает с диапазоном произвольного доступа: массивом (пара
 * указателей) или стандартным контейнером через пару итераторов.
 * Элементы — любого типа с компаратором порядка; перегрузка без
 * компаратора сортирует по возрастанию.
 *
 * @tparam RandomIt Итератор произвольного доступа.
 * @tparam Compare Функтор строгого порядка «меньше».
 */
template <typename RandomIt, typename Compare>
void librarySort(RandomIt first, RandomIt last, Compare compare)
{
    const std::size_t size = static_cast<std::size_t>(last - first);
    if (size < detail::kMinLibrarySortSize)
    {
        return;
    }

    using Value = typename std::remove_reference_t<decltype(*first)>;
    const std::size_t capacity = 2 * size + 1;
    std::vector<std::optional<Value>> buffer(capacity);

    std::size_t inserted = 0;
    std::size_t nextRebalance = 1;

    for (RandomIt current = first; current != last; ++current)
    {
        const Value& value = *current;
        const std::size_t position = detail::insertionPosition(buffer, value, compare);
        detail::placeWithShift(buffer, position, value);
        inserted += 1;

        if (inserted == nextRebalance)
        {
            detail::rebalance(buffer, inserted);
            nextRebalance *= 2;
        }
    }

    std::size_t output = 0;
    for (std::size_t index = 0; index < capacity && output < size; ++index)
    {
        if (buffer[index].has_value())
        {
            first[static_cast<std::ptrdiff_t>(output)] = std::move(*buffer[index]);
            output += 1;
        }
    }
}

/**
 * @brief Перегрузка librarySort с порядком по возрастанию.
 */
template <typename RandomIt>
void librarySort(RandomIt first, RandomIt last)
{
    librarySort(first, last, std::less<>());
}

}
