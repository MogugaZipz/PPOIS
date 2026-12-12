#pragma once

#include <iosfwd>
#include <string>

namespace delivery
{

/**
 * @brief Почтовый адрес доставки.
 *
 * Неизменяемый объект-значение: город, улица, дом и необязательная
 * квартира. Пустые город, улица и дом запрещены.
 */
class Address
{
public:
    /**
     * @brief Создаёт адрес.
     * @param city Город; не пустой.
     * @param street Улица; не пустая.
     * @param house Дом; не пустая строка (может быть «12а»).
     * @param apartment Квартира; 0 — адрес без квартиры (частный дом).
     * @throws InvalidDataException Если город, улица или дом пусты.
     */
    Address(std::string city, std::string street, std::string house, int apartment);

    /** @return Город. */
    const std::string& city() const;

    /** @return Улица. */
    const std::string& street() const;

    /** @return Дом. */
    const std::string& house() const;

    /** @return Квартира; 0 — если её нет. */
    int apartment() const;

    /** @return true, если адрес с квартирой. */
    bool hasApartment() const;

    bool operator==(const Address& other) const;
    bool operator!=(const Address& other) const;

    /** @brief Печатает адрес в формате «город, улица, дом, кв. N». */
    friend std::ostream& operator<<(std::ostream& os, const Address& address);

private:
    std::string city_;
    std::string street_;
    std::string house_;
    int apartment_;
};

}
