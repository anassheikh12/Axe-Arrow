#pragma once
#include <vector>
#include <memory>
#include <string>
#include "Item.h"

// ============================================================
//  Inventory  —  Container that owns a collection of Items.
//  Character HAS-A Inventory (composition).
// ============================================================
class Inventory
{
public:
    Inventory()  = default;
    ~Inventory() = default;

    // Add an item (transfers ownership)
    void addItem(std::unique_ptr<Item> item);

    // Remove item by name (returns true if found & removed)
    bool removeItem(const std::string& itemName);

    // Query
    bool  hasItem(const std::string& itemName) const;
    Item* getItem(const std::string& itemName) const;
    int   itemCount() const { return static_cast<int>(m_items.size()); }

    // Iterate
    const std::vector<std::unique_ptr<Item>>& getItems() const { return m_items; }

    void printContents() const; // debug helper (console)

private:
    std::vector<std::unique_ptr<Item>> m_items;
};
