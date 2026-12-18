#pragma once

#include "inventory.hpp"

#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>

namespace dnd
{

class ICharacterAction
{
public:
    virtual ~ICharacterAction() noexcept = default;

    virtual void UseSpecialAction() const = 0;
};

class BaseCharacter
{
private:
    std::string m_name;
    int m_health;
    int m_maxHealth;
    std::shared_ptr<Inventory> m_inventory;

public:
    BaseCharacter();
    BaseCharacter(std::string_view name, int health);
    BaseCharacter(const BaseCharacter& other);
    BaseCharacter(BaseCharacter&& other) noexcept;
    BaseCharacter& operator=(const BaseCharacter& other);
    BaseCharacter& operator=(BaseCharacter&& other) noexcept;
    virtual ~BaseCharacter() noexcept;

    [[nodiscard]] int GetHealth() const;
    [[nodiscard]] std::string_view GetName() const;
    [[nodiscard]] int GetInventorySize() const;
    [[nodiscard]] std::string_view GetKind() const;
    [[nodiscard]] virtual int GetAttackPower() const = 0;
    [[nodiscard]] virtual std::string Describe() const;
    [[nodiscard]] virtual std::unique_ptr<BaseCharacter> Clone() const = 0;

    void Attack(const Item& weapon) const;
    void Heal(const Item& potion);
    bool PickUpItem(const Item& item);
    void PrintStatus() const;

protected:
    [[nodiscard]] std::string Header() const;
    void CopyInventoryFrom(const BaseCharacter& source);
};

class Warrior : public BaseCharacter, public ICharacterAction
{
private:
    int m_strength;

public:
    Warrior();
    Warrior(std::string_view name, int health, int strength);
    Warrior(const Warrior& other);
    Warrior(Warrior&& other) noexcept;
    Warrior& operator=(const Warrior& other) = default;
    Warrior& operator=(Warrior&& other) noexcept = default;
    ~Warrior() noexcept override;

    [[nodiscard]] int GetAttackPower() const override;
    [[nodiscard]] std::string_view GetKind() const;
    [[nodiscard]] std::string Describe() const override;
    [[nodiscard]] std::unique_ptr<BaseCharacter> Clone() const override;
    void UseSpecialAction() const override;
};

class Mage final : public BaseCharacter, public ICharacterAction
{
private:
    int m_magicPower;

public:
    Mage();
    Mage(std::string_view name, int health, int magicPower);
    Mage(const Mage& other);
    Mage(Mage&& other) noexcept;
    Mage& operator=(const Mage& other) = default;
    Mage& operator=(Mage&& other) noexcept = default;
    ~Mage() noexcept override;

    [[nodiscard]] int GetAttackPower() const override;
    [[nodiscard]] std::string Describe() const override;
    [[nodiscard]] std::unique_ptr<BaseCharacter> Clone() const override;
    void UseSpecialAction() const override;
};

std::ostream& operator<<(std::ostream& out, const BaseCharacter& character);
}