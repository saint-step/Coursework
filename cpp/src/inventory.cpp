#include "inventory.hpp"
#include "character.hpp"
#include "game_constants.hpp"
#include "game_exception.hpp"

#include <iostream>
#include <utility>

namespace dnd
{

Inventory::Inventory()
    : m_items{ std::make_unique<Item[]>(INVENTORY_SIZE) }
    , m_count{ 0 }
    , m_capacity{ INVENTORY_SIZE }
{
}

Inventory::Inventory(const Inventory& other)
    : m_items{ std::make_unique<Item[]>(other.m_capacity) }
    , m_count{ other.m_count }
    , m_capacity{ other.m_capacity }
{
    for (int i = 0; i < m_count; ++i)
    {
        m_items[i] = other.m_items[i];
    }
}

Inventory::Inventory(Inventory&& other) noexcept
    : m_items{ std::move(other.m_items) }
    , m_count{ other.m_count }
    , m_capacity{ other.m_capacity }
{
    other.m_count = 0;
    other.m_capacity = 0;
}

Inventory& Inventory::operator=(const Inventory& other)
{
    if (this == &other)
    {
        return *this;
    }

    auto items = std::make_unique<Item[]>(other.m_capacity);
    for (int i = 0; i < other.m_count; ++i)
    {
        items[i] = other.m_items[i];
    }

    m_items = std::move(items);
    m_count = other.m_count;
    m_capacity = other.m_capacity;
    return *this;
}

Inventory& Inventory::operator=(Inventory&& other) noexcept
{
    if (this != &other)
    {
        m_items = std::move(other.m_items);
        m_count = other.m_count;
        m_capacity = other.m_capacity;
        other.m_count = 0;
        other.m_capacity = 0;
    }
    return *this;
}

Inventory::~Inventory() noexcept
{
}

bool Inventory::AddItem(const Item& item)
{
    if (m_count >= m_capacity)
    {
        throw GameRuleException{ "Инвентарь заполнен" };
    }
    m_items[m_count] = item;
    ++m_count;
    return true;
}

void Inventory::ShowItems(const BaseCharacter& owner) const
{
    if (m_count == 0)
    {
        std::cout << "Инвентарь персонажа " << owner.GetName() << " пуст.\n";
        return;
    }
    std::cout << "Инвентарь персонажа " << owner.GetName() << ":\n";
    for (int i = 0; i < m_count; ++i)
    {
        m_items[i].Print();
    }
}

int Inventory::GetSize() const
{
    return m_count;
}
}