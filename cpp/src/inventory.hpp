#pragma once

#include "item.hpp"
#include <memory>

namespace dnd
{

class BaseCharacter;

class Inventory
{
private:
    std::unique_ptr<Item[]> m_items;
    int m_count;
    int m_capacity;

public:
    Inventory();
    Inventory(const Inventory& other);
    Inventory(Inventory&& other) noexcept;
    Inventory& operator=(const Inventory& other);
    Inventory& operator=(Inventory&& other) noexcept;
    ~Inventory() noexcept;

    bool AddItem(const Item& item);
    void ShowItems(const BaseCharacter& owner) const;
    [[nodiscard]] int GetSize() const;
};

} 