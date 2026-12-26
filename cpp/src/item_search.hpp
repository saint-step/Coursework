#pragma once

#include "item.hpp"

#include <array>
#include <cstddef>
#include <string_view>

namespace dnd
{

inline constexpr std::size_t ITEM_COUNT{ 3 };

[[nodiscard]] inline const Item* FindItem(
    const std::array<Item, ITEM_COUNT>& items, std::string_view name)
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

[[nodiscard]] inline const Item* FindItem(
    const std::array<Item, ITEM_COUNT>& items, Item::Type type)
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
