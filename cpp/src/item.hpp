#pragma once

namespace dnd
{

class Character;

enum class PotionType
{
    eSmallHealth,
    eMediumHealth,
    eLargeHealth,
    eStoneSkin,
    eStrength
};

class Item
{
private:
    int m_healingAmount;
    PotionType m_type;

public:
    Item(PotionType type, int healingAmount);

    bool Use(Character& target) const;
    [[nodiscard]] PotionType GetType() const;
};

}
