#pragma once

#include <string>

namespace delivery
{

/** @brief Станция кухни: тип приготовления. */
enum class StationType
{
    Grill,
    Fryer,
    Salad,
    Oven,
    Drinks,
    Pack
};

/**
 * @brief Станция кухни ресторана.
 *
 * Станция готовит блюда своего типа и имеет ограниченную
 * вместимость одновременно готовящихся позиций.
 */
class KitchenStation
{
public:
    /**
     * @brief Создаёт станцию.
     * @param type Тип станции.
     * @param capacity Вместимость; положительная.
     * @throws InvalidDataException Если вместимость не положительна.
     */
    KitchenStation(StationType type, int capacity);

    /** @return Тип станции. */
    StationType type() const;

    /** @return Вместимость станции. */
    int capacity() const;

    /** @return Число занятых мест. */
    int busyCount() const;

    /** @return Число свободных мест. */
    int freeCount() const;

    /**
     * @brief Занимает место на станции.
     * @throws InvalidDataException Если станция заполнена.
     */
    void occupy();

    /**
     * @brief Освобождает место.
     * @throws InvalidDataException Если станция пуста.
     */
    void release();

    /** @return true, если есть свободные места. */
    bool hasFreePlace() const;

private:
    StationType type_;
    int capacity_;
    int busyCount_;
};

}
