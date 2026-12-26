#pragma once

#include "game_constants.hpp"
#include "inventory.hpp"
#include "item.hpp"

#include <random>
#include <string>
#include <string_view>

namespace dnd
{

class Monster;

enum class AttackSkill
{
    eBasic,
    eStrong,
    eSuper
};

enum class SkillUpgrade
{
    eHealth,
    eDamage,
    eBasicAccuracy,
    eStrongAccuracy,
    eSuperCharge,
    eEvasion,
    eDefense
};

class Character
{
private:
    std::string m_name;
    int m_health;
    int m_maxHealth;
    int m_damageUpgradeCount{ 0 };
    int m_healthUpgradeCount{ 0 };
    int m_experience{ 0 };
    int m_experienceToNextLevel{ XP_PER_LEVEL };
    int m_level{ 1 };
    int m_skillPoints{ 0 };
    int m_superAttackKills{ 0 };
    int m_coins{ 0 };
    int m_evasionUpgradeCount{ 0 };
    int m_defenseUpgradeCount{ 0 };
    int m_stoneSkinTurns{ 0 };
    int m_strengthTurns{ 0 };
    bool m_basicAccuracyUpgraded{ false };
    bool m_strongAccuracyUpgraded{ false };
    bool m_superChargeUpgraded{ false };
    Inventory m_inventory;

protected:
    Character(std::string name, int maxHealth);
    [[nodiscard]] int GetDamageBonus() const;
    [[nodiscard]] int GetDefenseUpgradeReduction() const;

public:
    virtual ~Character() noexcept = default;

    [[nodiscard]] std::string_view GetName() const;
    [[nodiscard]] int GetHealth() const;
    [[nodiscard]] int GetMaxHealth() const;
    [[nodiscard]] bool IsAlive() const;
    [[nodiscard]] int GetLevel() const;
    [[nodiscard]] int GetExperience() const;
    [[nodiscard]] int GetExperienceToNextLevel() const;
    [[nodiscard]] int GetSkillPoints() const;
    [[nodiscard]] int GetCoins() const;
    [[nodiscard]] int GetStoneSkinTurns() const;
    [[nodiscard]] int GetStrengthTurns() const;
    [[nodiscard]] virtual int GetDamageReduction() const;
    [[nodiscard]] virtual int GetPotionHealingBonus() const;
    [[nodiscard]] virtual int GetBasicHitChanceBonus() const;
    [[nodiscard]] virtual int GetStrongHitChanceBonus() const;
    [[nodiscard]] virtual int GetCoinBonus() const;
    [[nodiscard]] virtual int GetBaseEvasionBonus() const;
    [[nodiscard]] virtual std::string_view GetClassName() const = 0;
    [[nodiscard]] virtual std::string_view GetClassDescription() const = 0;
    [[nodiscard]] virtual int GetAttackDamage() const = 0;
    [[nodiscard]] virtual std::string_view GetAttackName(AttackSkill skill) const = 0;
    [[nodiscard]] int GetHitChance(AttackSkill skill) const;
    [[nodiscard]] int RollAttackDamage(
        AttackSkill skill,
        std::mt19937& randomEngine) const;
    [[nodiscard]] int GetSuperAttackKills() const;
    [[nodiscard]] int GetSuperAttackKillsRequired() const;
    [[nodiscard]] bool IsSuperAttackReady() const;
    [[nodiscard]] bool CanApplyUpgrade(SkillUpgrade upgrade) const;
    [[nodiscard]] int GetEvasionChance() const;
    [[nodiscard]] bool TryEvade(std::mt19937& randomEngine) const;
    [[nodiscard]] static std::string_view GetUpgradeName(SkillUpgrade upgrade);
    int AddExperience(int amount);
    bool ApplyUpgrade(SkillUpgrade upgrade);
    bool RegisterMonsterKill();
    bool ConsumeSuperAttackCharge();
    void AddCoins(int amount);
    bool SpendCoins(int amount);
    void ApplyStoneSkin(int turns);
    void ApplyStrength(int turns);
    void AdvanceBuffTurn();
    void AdvanceStrengthTurn();
    void AdvanceStoneSkinTurn();

    int TakeDamage(int amount);
    int Heal(int amount);
    void AddPotion(int healingAmount);
    void AddPotion(PotionType type);
    bool UsePotion();
    bool UsePotion(PotionType type);
    [[nodiscard]] int GetPotionCount() const;
    [[nodiscard]] int GetPotionCount(PotionType type) const;
};

class Warrior final : public Character
{
public:
    Warrior();
    [[nodiscard]] std::string_view GetClassName() const override;
    [[nodiscard]] std::string_view GetClassDescription() const override;
    [[nodiscard]] int GetAttackDamage() const override;
    [[nodiscard]] std::string_view GetAttackName(AttackSkill skill) const override;
    [[nodiscard]] int GetBaseEvasionBonus() const override;
};

class Mage final : public Character
{
public:
    Mage();
    [[nodiscard]] std::string_view GetClassName() const override;
    [[nodiscard]] std::string_view GetClassDescription() const override;
    [[nodiscard]] int GetAttackDamage() const override;
    [[nodiscard]] std::string_view GetAttackName(AttackSkill skill) const override;
    [[nodiscard]] int GetBaseEvasionBonus() const override;
};

class Rogue final : public Character
{
public:
    Rogue();
    [[nodiscard]] std::string_view GetClassName() const override;
    [[nodiscard]] std::string_view GetClassDescription() const override;
    [[nodiscard]] int GetAttackDamage() const override;
    [[nodiscard]] std::string_view GetAttackName(AttackSkill skill) const override;
    [[nodiscard]] int GetBaseEvasionBonus() const override;
};

class Paladin final : public Character
{
public:
    Paladin();
    [[nodiscard]] std::string_view GetClassName() const override;
    [[nodiscard]] std::string_view GetClassDescription() const override;
    [[nodiscard]] int GetAttackDamage() const override;
    [[nodiscard]] std::string_view GetAttackName(AttackSkill skill) const override;
    [[nodiscard]] int GetDamageReduction() const override;
    [[nodiscard]] int GetBaseEvasionBonus() const override;
};

class Ranger final : public Character
{
public:
    Ranger();
    [[nodiscard]] std::string_view GetClassName() const override;
    [[nodiscard]] std::string_view GetClassDescription() const override;
    [[nodiscard]] int GetAttackDamage() const override;
    [[nodiscard]] std::string_view GetAttackName(AttackSkill skill) const override;
    [[nodiscard]] int GetBasicHitChanceBonus() const override;
    [[nodiscard]] int GetBaseEvasionBonus() const override;
};

class Berserker final : public Character
{
public:
    Berserker();
    [[nodiscard]] std::string_view GetClassName() const override;
    [[nodiscard]] std::string_view GetClassDescription() const override;
    [[nodiscard]] int GetAttackDamage() const override;
    [[nodiscard]] std::string_view GetAttackName(AttackSkill skill) const override;
    [[nodiscard]] int GetBaseEvasionBonus() const override;
};

class Cleric final : public Character
{
public:
    Cleric();
    [[nodiscard]] std::string_view GetClassName() const override;
    [[nodiscard]] std::string_view GetClassDescription() const override;
    [[nodiscard]] int GetAttackDamage() const override;
    [[nodiscard]] std::string_view GetAttackName(AttackSkill skill) const override;
    [[nodiscard]] int GetPotionHealingBonus() const override;
    [[nodiscard]] int GetBaseEvasionBonus() const override;
};

class Necromancer final : public Character
{
public:
    Necromancer();
    [[nodiscard]] std::string_view GetClassName() const override;
    [[nodiscard]] std::string_view GetClassDescription() const override;
    [[nodiscard]] int GetAttackDamage() const override;
    [[nodiscard]] std::string_view GetAttackName(AttackSkill skill) const override;
    [[nodiscard]] int GetCoinBonus() const override;
    [[nodiscard]] int GetBaseEvasionBonus() const override;
};

class Assassin final : public Character
{
public:
    Assassin();
    [[nodiscard]] std::string_view GetClassName() const override;
    [[nodiscard]] std::string_view GetClassDescription() const override;
    [[nodiscard]] int GetAttackDamage() const override;
    [[nodiscard]] std::string_view GetAttackName(AttackSkill skill) const override;
    [[nodiscard]] int GetStrongHitChanceBonus() const override;
    [[nodiscard]] int GetBaseEvasionBonus() const override;
};

class Druid final : public Character
{
public:
    Druid();
    [[nodiscard]] std::string_view GetClassName() const override;
    [[nodiscard]] std::string_view GetClassDescription() const override;
    [[nodiscard]] int GetAttackDamage() const override;
    [[nodiscard]] std::string_view GetAttackName(AttackSkill skill) const override;
    [[nodiscard]] int GetCoinBonus() const override;
    [[nodiscard]] int GetBaseEvasionBonus() const override;
};

}
