#pragma once

#include <string>
#include <vector>

namespace delivery
{

/**
 * @brief Журнал отслеживания доставки.
 *
 * Записи «событие — минута суток» по одному заказу: собран,
 * выдан курьеру, в пути, доставлен.
 */
class DeliveryTracking
{
public:
    /** @brief Событие доставки. */
    struct Event
    {
        std::string description;
        int atMinute;
    };

    /**
     * @brief Создаёт журнал отслеживания.
     * @param orderNumber Номер заказа.
     * @throws InvalidDataException Если номер пуст.
     */
    explicit DeliveryTracking(std::string orderNumber);

    /** @return Номер заказа. */
    const std::string& orderNumber() const;

    /**
     * @brief Добавляет событие отслеживания.
     * @param description Описание события; не пустое.
     * @param atMinute Минута суток.
     * @throws InvalidDataException Если описание пусто.
     */
    void addEvent(const std::string& description, int atMinute);

    /** @return События журнала. */
    const std::vector<Event>& events() const;

    /** @return Число событий. */
    std::size_t eventCount() const;

    /**
     * @brief Последнее событие.
     * @throws InvalidDataException Если журнал пуст.
     */
    const Event& lastEvent() const;

private:
    std::string orderNumber_;
    std::vector<Event> events_;
};

}
