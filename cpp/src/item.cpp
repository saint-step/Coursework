#include "item.hpp"

#include "character.hpp"

namespace dnd
{

Item::Item(PotionType type, int healingAmount)
    : m_healingAmount{ healingAmount }
    , m_type{ type }
{
}

bool Item::Use(Character& target) const
{
    switch (m_type)
    {
    case PotionType::eSmallHealth:
    case PotionType::eMediumHealth:
    case PotionType::eLargeHealth:
        return target.Heal(m_healingAmount + target.GetPotionHealingBonus()) > 0;
    case PotionType::eStoneSkin:
        target.ApplyStoneSkin(BUFF_TURNS);
        return true;
    case PotionType::eStrength:
        target.ApplyStrength(BUFF_TURNS);
        return true;
    }
    return false;
}

PotionType Item::GetType() const
{
    return m_type;
}
}
