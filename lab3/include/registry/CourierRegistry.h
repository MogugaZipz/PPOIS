#pragma once

#include <memory>
#include <string>
#include <vector>

#include "people/Courier.h"

namespace delivery
{

/**
 * @brief Реестр курьеров сервиса доставки.
 *
 * Владеет курьерами через shared_ptr, ищет по имени и отбирает
 * свободных курьеров.
 */
class CourierRegistry
{
public:
    /**
     * @brief Регистрирует курьера.
     * @param courier Курьер.
     * @throws InvalidDataException Если курьер пуст или дубликат.
     */
    void registerCourier(std::shared_ptr<Courier> courier);

    /**
     * @brief Ищет курьера по имени.
     * @param name Имя.
     * @return Указатель или nullptr.
     */
    std::shared_ptr<Courier> findByName(const std::string& name) const;

    /**
     * @brief Отбирает свободных курьеров.
     * @return Курьеры в состоянии Available.
     */
    std::vector<std::shared_ptr<Courier>> availableCouriers() const;

    /** @return Все курьеры. */
    const std::vector<std::shared_ptr<Courier>>& couriers() const;

    /** @return Число курьеров. */
    std::size_t size() const;

    /** @brief Удаляет все записи. */
    void clear();

private:
    std::vector<std::shared_ptr<Courier>> couriers_;
};

}
