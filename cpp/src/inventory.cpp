#include "inventory.hpp"

#include "character.hpp"
#include "game_constants.hpp"

namespace dnd
{

void Inventory::AddPotion(int healingAmount)
{
    m_potions.emplace_back(PotionType::eSmallHealth, healingAmount);
}

void Inventory::AddPotion(PotionType type)
{
    switch (type)
    {
    case PotionType::eSmallHealth:
        m_potions.emplace_back(type, POTION_HEAL_AMOUNT);
        break;
    case PotionType::eMediumHealth:
        m_potions.emplace_back(type, MEDIUM_POTION_HEAL_AMOUNT);
        break;
    case PotionType::eLargeHealth:
        m_potions.emplace_back(type, LARGE_POTION_HEAL_AMOUNT);
        break;
    case PotionType::eStoneSkin:
        m_potions.emplace_back(type, 0);
        break;
    case PotionType::eStrength:
        m_potions.emplace_back(type, 0);
        break;
    }
}

std::size_t Inventory::FindPotionIndex(PotionType type) const
{
    for (std::size_t index = 0; index < m_potions.size(); ++index)
    {
        if (m_potions[index].GetType() == type)
        {
            return index;
        }
    }
    return m_potions.size();
}

bool Inventory::UsePotion(Character& owner)
{
    if (m_potions.empty() || owner.GetHealth() >= owner.GetMaxHealth())
    {
        return false;
    }

    if (!m_potions.front().Use(owner))
    {
        return false;
    }

    m_potions.erase(m_potions.begin());
    return true;
}

int Inventory::GetPotionCount() const
{
    return static_cast<int>(m_potions.size());
}

bool Inventory::UsePotion(Character& owner, PotionType type)
{
    const std::size_t index = FindPotionIndex(type);
    if (index == m_potions.size())
    {
        return false;
    }
    if (!m_potions[index].Use(owner))
    {
        return false;
    }
    m_potions.erase(m_potions.begin() + static_cast<std::ptrdiff_t>(index));
    return true;
}

int Inventory::GetPotionCount(PotionType type) const
{
    int count = 0;
    for (const Item& potion : m_potions)
    {
        if (potion.GetType() == type)
        {
            ++count;
        }
    }
    return count;
}

}
