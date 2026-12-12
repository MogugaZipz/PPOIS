#include "exceptions.h"
#include "pharmacy/pharmacy.h"

StockItem::StockItem(const std::string& name, int quantity, int min_quantity):
    name(name), quantity(quantity), min_quantity(min_quantity)
{
}

void StockItem::add(int amount)
{
    quantity += amount;
}

void StockItem::take(int amount)
{
    if (amount > quantity)
    {
        throw InsufficientStockException("Недостаточно на складе: " + name);
    }
    quantity -= amount;
}

bool StockItem::needs_restock() const
{
    return quantity < min_quantity;
}

const std::string& StockItem::get_name() const
{
    return name;
}
