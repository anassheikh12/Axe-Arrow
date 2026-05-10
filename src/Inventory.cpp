#include "Inventory.h"
#include "Item.h"
#include <iostream>

// ============================================================
//  Inventory  —  Container implementation
// ============================================================

void Inventory::addItem(std::unique_ptr<Item> item)
{
    m_items.push_back(std::move(item));
}

bool Inventory::removeItem(const std::string& itemName)
{
    for (auto it = m_items.begin(); it != m_items.end(); ++it)
    {
        if ((*it)->getName() == itemName)
        {
            m_items.erase(it);
            return true;
        }
    }
    return false;
}

bool Inventory::hasItem(const std::string& itemName) const
{
    for (const auto& item : m_items)
    {
        if (item->getName() == itemName)
            return true;
    }
    return false;
}

Item* Inventory::getItem(const std::string& itemName) const
{
    for (const auto& item : m_items)
    {
        if (item->getName() == itemName)
            return item.get();
    }
    return nullptr;
}

void Inventory::printContents() const
{
    std::cout << "Inventory (" << m_items.size() << " items):\n";
    for (const auto& item : m_items)
    {
        std::cout << "  - " << item->getName() 
                  << " [" << item->getType() << "]\n";
    }
}