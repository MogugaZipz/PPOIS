#pragma once

#include <string>
#include <vector>

#include "restaurants/KitchenStation.h"

namespace delivery
{

/**
 * @brief Кухня ресторана: станции и очередь приготовления.
 *
 * Заказы ставятся в очередь по номеру, каждая позиция занимает
 * место на станции соответствующего типа.
 */
class Kitchen
{
public:
    /**
     * @brief Создает пустую кухню без станций.
     */
    Kitchen();

    /**
     * @brief Добавляет станцию на кухню.
     * @param station Станция.
     * @throws InvalidDataException Если станция такого типа уже есть.
     */
    void addStation(const KitchenStation& station);

    /**
     * @brief Ставит заказ в очередь приготовления.
     * @param orderNumber Номер заказа.
     * @param positions Число позиций заказа.
     * @param stationType Станция, на которой готовится заказ.
     * @throws InvalidDataException Если станции нет или она заполнена.
     */
    void acceptOrder(const std::string& orderNumber, int positions, StationType stationType);

    /**
     * @brief Отмечает заказ приготовленным.
     * @param orderNumber Номер заказа.
     * @param stationType Станция приготовления.
     * @throws InvalidDataException Если заказа в очереди нет.
     */
    void completeOrder(const std::string& orderNumber, StationType stationType);

    /** @return Длина очереди приготовления. */
    int queueLength() const;

    /** @return Станции кухни. */
    const std::vector<KitchenStation>& stations() const;

    /**
     * @brief Ищет станцию по типу.
     * @param stationType Тип станции.
     * @return Указатель на станцию или nullptr.
     */
    const KitchenStation* findStation(StationType stationType) const;

    /**
     * @brief Ищет станцию по типу для управления.
     * @param stationType Тип станции.
     * @return Указатель на станцию или nullptr.
     */
    KitchenStation* findStation(StationType stationType);

    /**
     * @brief Занятость кухни.
     * @return Сумма занятых мест всех станций.
     */
    int totalBusy() const;

private:

    struct QueueEntry
    {
        std::string orderNumber;
        StationType stationType;
        int positions;
    };

    std::vector<KitchenStation> stations_;
    std::vector<QueueEntry> queue_;
};

}
