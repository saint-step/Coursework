#pragma once

#include "item.hpp"

#include <array>
#include <vector>

namespace dnd
{

class Character;

class Inventory
{
private:
    std::vector<Item> m_potions;
    [[nodiscard]] std::size_t FindPotionIndex(PotionType type) const;

public:
    void AddPotion(int healingAmount);
    void AddPotion(PotionType type);
    bool UsePotion(Character& owner);
    bool UsePotion(Character& owner, PotionType type);
    [[nodiscard]] int GetPotionCount() const;
    [[nodiscard]] int GetPotionCount(PotionType type) const;
};

}
