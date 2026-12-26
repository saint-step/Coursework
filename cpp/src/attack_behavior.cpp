#include "attack_behavior.hpp"

#include "character.hpp"
#include "game_exception.hpp"
#include "game_constants.hpp"
#include "item.hpp"

#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace dnd
{

int NormalAttackBehavior::CalculateDamage(int attackPower, int weaponDamage) const
{
    return attackPower + weaponDamage;
}

std::string_view NormalAttackBehavior::GetName() const
{
    return "Обычная атака";
}

int StrongAttackBehavior::CalculateDamage(int attackPower, int weaponDamage) const
{
    return (attackPower + weaponDamage) * STRONG_ATTACK_FACTOR;
}

std::string_view StrongAttackBehavior::GetName() const
{
    return "Сильная атака";
}

CombatSystem::CombatSystem(std::unique_ptr<IAttackBehavior> behavior)
    : m_behavior{ std::move(behavior) }
{
    if (!m_behavior)
    {
        throw std::invalid_argument{ "Не задано поведение атаки" };
    }
}

void CombatSystem::SetBehavior(std::unique_ptr<IAttackBehavior> behavior)
{
    if (!behavior)
    {
        throw std::invalid_argument{ "Не задано поведение атаки" };
    }
    m_behavior = std::move(behavior);
}

void CombatSystem::Attack(const BaseCharacter& character, const Item& weapon) const
{
    if (weapon.GetType() != Item::Type::eWeapon)
    {
        throw GameRuleException{ std::string{ weapon.GetName() } + " не является оружием" };
    }

    const int damage = m_behavior->CalculateDamage(character.GetAttackPower(), weapon.GetDamage());
    std::cout << m_behavior->GetName() << ": " << character.GetName()
              << " наносит " << damage << " урона\n";
}

}
