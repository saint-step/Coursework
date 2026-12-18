#pragma once

#include "item.hpp"

#include <array>
#include <string_view>

namespace dnd
{

[[nodiscard]] inline const Item* FindItem(const std::array<Item, 3>& items, std::string_view name)
{
    for (const Item& item : items)
    {
        if (item.GetName() == name)
        {
            return &item;
        }
    }
    return nullptr;
}

[[nodiscard]] inline const Item* FindItem(const std::array<Item, 3>& items, Item::Type type)
{
    for (const Item& item : items)
    {
        if (item.GetType() == type)
        {
            return &item;
        }
    }
    return nullptr;
}

}
