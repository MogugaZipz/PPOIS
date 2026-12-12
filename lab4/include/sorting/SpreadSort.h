#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <iterator>
#include <type_traits>
#include <utility>
#include <vector>

namespace sorting
{

namespace detail
{

/** @brief Размер, ниже которого диапазон сортируется вставками. */
constexpr std::size_t kSmallRangeSize = 16;

/** @brief Число сэмплов для разбиения на корзины. */
constexpr std::size_t kSampleCount = 8;

/**
 * @brief Сортировка вставками для коротких диапазонов.
 *
 * Базовый случай спредсорта: короткие и вырожденные корзины.
 *
 * @param first Начало диапазона.
 * @param last Конец диапазона.
 * @param compare Компаратор порядка.
 */
template <typename RandomIt, typename Compare>
void insertionSortRange(RandomIt first, RandomIt last, Compare compare)
{
    if (first == last)
    {
        return;
    }
    for (RandomIt current = first + 1; current != last; ++current)
    {
        auto value = std::move(*current);
        RandomIt hole = current;
        while (hole != first && compare(value, *(hole - 1)))
        {
            *hole = std::move(*(hole - 1));
            --hole;
        }
        *hole = std::move(value);
    }
}

/**
 * @brief Индекс корзины элемента: число сэмплов, меньших элемента.
 * @param samples Отсортированные сэмплы.
 * @param value Элемент.
 * @param compare Компаратор порядка.
 */
template <typename Value, typename Compare>
std::size_t bucketIndex(const std::vector<Value>& samples, const Value& value, Compare compare)
{
    return static_cast<std::size_t>(
        std::lower_bound(samples.begin(), samples.end(), value, compare) - samples.begin());
}

} // namespace detail

/**
 * @brief Обобщённая сортировка spreadsort.
 *
 * Идея алгоритма — «разбросать» элементы по корзинам по приблизительным
 * границам и сортировать корзины по отдельности: из диапазона берутся
 * сэмплы, сортируются и становятся границами корзин; каждый элемент
 * попадает в корзину бинарным поиском по сэмплам. Корзины, сопоставимые
 * с исходным диапазоном, считаются вырожденными и сортируются вставками,
 * гарантируя окончание рекурсии. Средняя сложность O(n log(n / k));
 * дополнительная память O(n).
 *
 * Работает с диапазоном произвольного доступа: массивом или стандартным
 * контейнером; элементы — любого типа с компаратором порядка.
 *
 * @tparam RandomIt Итератор произвольного доступа.
 * @tparam Compare Функтор строгого порядка «меньше».
 */
template <typename RandomIt, typename Compare>
void spreadSort(RandomIt first, RandomIt last, Compare compare)
{
    const std::size_t size = static_cast<std::size_t>(last - first);
    if (size < detail::kSmallRangeSize)
    {
        detail::insertionSortRange(first, last, compare);
        return;
    }

    using Value = typename std::remove_reference_t<decltype(*first)>;

    std::vector<Value> samples;
    samples.reserve(detail::kSampleCount);
    const std::size_t step = size / (detail::kSampleCount + 1);
    for (std::size_t number = 1; number <= detail::kSampleCount; ++number)
    {
        samples.push_back(first[static_cast<std::ptrdiff_t>(number * step)]);
    }
    std::sort(samples.begin(), samples.end(), compare);

    std::vector<Value> values(first, last);
    std::vector<std::vector<Value>> buckets(samples.size() + 1);
    for (Value& value : values)
    {
        buckets[detail::bucketIndex(samples, value, compare)].push_back(std::move(value));
    }

    RandomIt output = first;
    for (std::vector<Value>& bucket : buckets)
    {
        if (bucket.size() < detail::kSmallRangeSize || bucket.size() == size)
        {
            detail::insertionSortRange(bucket.begin(), bucket.end(), compare);
        }
        else
        {
            spreadSort(bucket.begin(), bucket.end(), compare);
        }
        for (Value& value : bucket)
        {
            *output = std::move(value);
            ++output;
        }
    }
}

/**
 * @brief Перегрузка spreadSort с порядком по возрастанию.
 */
template <typename RandomIt>
void spreadSort(RandomIt first, RandomIt last)
{
    spreadSort(first, last, std::less<>());
}

}
