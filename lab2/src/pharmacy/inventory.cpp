#include "exceptions.h"
#include "pharmacy/pharmacy.h"

void Inventory::add_item(const StockItem& item)
{
    items.emplace(item.get_name(), item);
}

void Inventory::restock(const std::string& name, int amount)
{
    find_item(name).add(amount);
}

void Inventory::consume(const std::string& name, int amount)
{
    find_item(name).take(amount);
}

std::vector<StockItem> Inventory::low_stock() const
{
    std::vector<StockItem> result;
    for (const auto& [name, item] : items)
    {
        if (item.needs_restock())
        {
            result.push_back(item);
        }
    }
    return result;
}

StockItem& Inventory::find_item(const std::string& name)
{
    auto found = items.find(name);
    if (found == items.end())
    {
        throw NotFoundException("Нет позиции на складе: " + name);
    }
    return found->second;
}
