#include "character.hpp"

#include "game_exception.hpp"
#include "game_constants.hpp"

#include <iostream>
#include <utility>

namespace dnd
{

BaseCharacter::BaseCharacter()
    : m_name{ "Безымянный" }
    , m_health{ DEFAULT_HEALTH }
    , m_maxHealth{ DEFAULT_HEALTH }
    , m_inventory{ std::make_shared<Inventory>() }
{
    std::cout << "Конструктор BaseCharacter\n";
}

BaseCharacter::BaseCharacter(std::string_view name, int health)
    : m_name{ name }
    , m_health{ health }
    , m_maxHealth{ health }
    , m_inventory{ std::make_shared<Inventory>() }
{
    std::cout << "Конструктор BaseCharacter\n";
}

BaseCharacter::BaseCharacter(const BaseCharacter& other)
    : m_name{ other.m_name }
    , m_health{ other.m_health }
    , m_maxHealth{ other.m_maxHealth }
    , m_inventory{ other.m_inventory }
{
    std::cout << "Копирующий конструктор BaseCharacter\n";
}

BaseCharacter::BaseCharacter(BaseCharacter&& other) noexcept
    : m_name{ std::move(other.m_name) }
    , m_health{ other.m_health }
    , m_maxHealth{ other.m_maxHealth }
    , m_inventory{ std::move(other.m_inventory) }
{
    std::cout << "Перемещающий конструктор BaseCharacter\n";
}

BaseCharacter& BaseCharacter::operator=(const BaseCharacter& other)
{
    if (this == &other)
    {
        return *this;
    }

    m_name = other.m_name;
    m_health = other.m_health;
    m_maxHealth = other.m_maxHealth;
    m_inventory = other.m_inventory;
    return *this;
}

BaseCharacter& BaseCharacter::operator=(BaseCharacter&& other) noexcept
{
    if (this != &other)
    {
        m_name = std::move(other.m_name);
        m_health = other.m_health;
        m_maxHealth = other.m_maxHealth;
        m_inventory = std::move(other.m_inventory);
    }
    return *this;
}

BaseCharacter::~BaseCharacter() noexcept
{
    std::cout << "Деструктор BaseCharacter\n";
}

int BaseCharacter::GetHealth() const
{
    return m_health;
}

std::string_view BaseCharacter::GetName() const
{
    return m_name;
}

int BaseCharacter::GetInventorySize() const
{
    return m_inventory->GetSize();
}

std::string_view BaseCharacter::GetKind() const
{
    return "Персонаж";
}

std::string BaseCharacter::Header() const
{
    return m_name + " | HP: " + std::to_string(m_health) + "/" + std::to_string(m_maxHealth);
}

void BaseCharacter::CopyInventoryFrom(const BaseCharacter& source)
{
    m_inventory = std::make_shared<Inventory>(*source.m_inventory);
}

std::string BaseCharacter::Describe() const
{
    return Header();
}

void BaseCharacter::Attack(const Item& weapon) const
{
    if (weapon.GetType() != Item::Type::eWeapon)
    {
        throw GameRuleException{ std::string{ weapon.GetName() } + " не является оружием" };
    }
    std::cout << m_name << " атакует с помощью " << weapon.GetName()
              << " на " << weapon.GetDamage() + GetAttackPower() << " урона!\n";
}

void BaseCharacter::Heal(const Item& potion)
{
    if (m_health >= m_maxHealth)
    {
        throw GameRuleException{ "Здоровье уже максимальное" };
    }

    if (potion.GetType() != Item::Type::ePotion)
    {
        throw GameRuleException{ std::string{ potion.GetName() } + " не является зельем" };
    }

    m_health += potion.GetHeal();
    if (m_health > m_maxHealth)
    {
        m_health = m_maxHealth;
    }
    std::cout << m_name << " выпил " << potion.GetName()
              << ". Текущее HP: " << m_health << "\n";
}

bool BaseCharacter::PickUpItem(const Item& item)
{
    return m_inventory->AddItem(item);
}

void BaseCharacter::PrintStatus() const
{
    std::cout << Describe() << "\n";
    m_inventory->ShowItems(*this);
}

std::ostream& operator<<(std::ostream& out, const BaseCharacter& character)
{
    return out << character.Describe();
}

Warrior::Warrior()
    : BaseCharacter()
    , m_strength{ DEFAULT_STRENGTH }
{
    std::cout << "Конструктор Warrior\n";
}

Warrior::Warrior(std::string_view name, int health, int strength)
    : BaseCharacter(name, health)
    , m_strength{ strength }
{
    std::cout << "Конструктор Warrior\n";
}

Warrior::Warrior(const Warrior& other)
    : BaseCharacter(other)
    , m_strength{ other.m_strength }
{
    std::cout << "Копирующий конструктор Warrior\n";
}

Warrior::Warrior(Warrior&& other) noexcept
    : BaseCharacter(std::move(other))
    , m_strength{ other.m_strength }
{
    std::cout << "Перемещающий конструктор Warrior\n";
}

Warrior::~Warrior() noexcept
{
    std::cout << "Деструктор Warrior\n";
}

int Warrior::GetAttackPower() const
{
    return m_strength;
}

std::string Warrior::Describe() const
{
    return BaseCharacter::Describe() + " | Воин, сила: " + std::to_string(m_strength);
}

std::string_view Warrior::GetKind() const
{
    return "Воин";
}

void Warrior::UseSpecialAction() const
{
    std::cout << "Воин выполняет силовой удар\n";
}

std::unique_ptr<BaseCharacter> Warrior::Clone() const
{
    auto clone = std::make_unique<Warrior>(*this);
    clone->CopyInventoryFrom(*this);
    return clone;
}

Mage::Mage()
    : BaseCharacter()
    , m_magicPower{ DEFAULT_MAGIC }
{
    std::cout << "Конструктор Mage\n";
}

Mage::Mage(std::string_view name, int health, int magicPower)
    : BaseCharacter(name, health)
    , m_magicPower{ magicPower }
{
    std::cout << "Конструктор Mage\n";
}

Mage::Mage(const Mage& other)
    : BaseCharacter(other)
    , m_magicPower{ other.m_magicPower }
{
    std::cout << "Копирующий конструктор Mage\n";
}

Mage::Mage(Mage&& other) noexcept
    : BaseCharacter(std::move(other))
    , m_magicPower{ other.m_magicPower }
{
    std::cout << "Перемещающий конструктор Mage\n";
}

Mage::~Mage() noexcept
{
    std::cout << "Деструктор Mage\n";
}

int Mage::GetAttackPower() const
{
    return m_magicPower;
}

void Mage::UseSpecialAction() const
{
    std::cout << "Маг использует заклинание\n";
}

std::string Mage::Describe() const
{
    return "Маг " + std::string(GetName())
        + " | магическая сила: " + std::to_string(m_magicPower);
}

std::unique_ptr<BaseCharacter> Mage::Clone() const
{
    auto clone = std::make_unique<Mage>(*this);
    clone->CopyInventoryFrom(*this);
    return clone;
}
}