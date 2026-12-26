#pragma once

#include <memory>
#include <string_view>

namespace dnd
{

class BaseCharacter;
class Item;

class IAttackBehavior
{
public:
    virtual ~IAttackBehavior() noexcept = default;

    [[nodiscard]] virtual int CalculateDamage(int attackPower, int weaponDamage) const = 0;
    [[nodiscard]] virtual std::string_view GetName() const = 0;
};

class NormalAttackBehavior : public IAttackBehavior
{
public:
    [[nodiscard]] int CalculateDamage(int attackPower, int weaponDamage) const override;
    [[nodiscard]] std::string_view GetName() const override;
};

class StrongAttackBehavior : public IAttackBehavior
{
public:
    [[nodiscard]] int CalculateDamage(int attackPower, int weaponDamage) const override;
    [[nodiscard]] std::string_view GetName() const override;
};

class CombatSystem
{
private:
    std::unique_ptr<IAttackBehavior> m_behavior;

public:
    explicit CombatSystem(std::unique_ptr<IAttackBehavior> behavior);
    ~CombatSystem() noexcept = default;

    void SetBehavior(std::unique_ptr<IAttackBehavior> behavior);
    void Attack(const BaseCharacter& character, const Item& weapon) const;
};

}
