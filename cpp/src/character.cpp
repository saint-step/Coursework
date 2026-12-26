#include "character.hpp"

#include "game_constants.hpp"

#include <algorithm>
#include <utility>

namespace dnd
{

Character::Character(std::string name, int maxHealth)
    : m_name{ std::move(name) }
    , m_health{ maxHealth }
    , m_maxHealth{ maxHealth }
{
}

std::string_view Character::GetName() const
{
    return m_name;
}

int Character::GetHealth() const
{
    return m_health;
}

int Character::GetMaxHealth() const
{
    return m_maxHealth;
}

int Character::GetLevel() const
{
    return m_level;
}

int Character::GetExperience() const
{
    return m_experience;
}

int Character::GetExperienceToNextLevel() const
{
    return m_experienceToNextLevel;
}

int Character::GetSkillPoints() const
{
    return m_skillPoints;
}

int Character::GetDamageBonus() const
{
    return m_damageUpgradeCount * DAMAGE_UPGRADE_AMOUNT;
}

int Character::GetDefenseUpgradeReduction() const
{
    return m_defenseUpgradeCount * DEFENSE_UPGRADE_AMOUNT;
}

int Character::GetDamageReduction() const
{
    return GetDefenseUpgradeReduction();
}

int Character::GetPotionHealingBonus() const
{
    return 0;
}

int Character::GetBasicHitChanceBonus() const
{
    return 0;
}

int Character::GetStrongHitChanceBonus() const
{
    return 0;
}

int Character::GetCoinBonus() const
{
    return 0;
}

int Character::GetBaseEvasionBonus() const
{
    return 0;
}

int Character::GetEvasionChance() const
{
    return std::min(
        100,
        BASE_EVASION_CHANCE
            + GetBaseEvasionBonus()
            + m_evasionUpgradeCount * EVASION_UPGRADE_AMOUNT);
}

bool Character::TryEvade(std::mt19937& randomEngine) const
{
    std::uniform_int_distribution<int> evasionDistribution{ 1, 100 };
    return evasionDistribution(randomEngine) <= GetEvasionChance();
}

int Character::GetCoins() const
{
    return m_coins;
}

int Character::GetStoneSkinTurns() const
{
    return m_stoneSkinTurns;
}

int Character::GetStrengthTurns() const
{
    return m_strengthTurns;
}

void Character::AddCoins(int amount)
{
    m_coins += std::max(0, amount);
}

bool Character::SpendCoins(int amount)
{
    if (amount < 0 || amount > m_coins)
    {
        return false;
    }
    m_coins -= amount;
    return true;
}

void Character::ApplyStoneSkin(int turns)
{
    m_stoneSkinTurns = std::max(m_stoneSkinTurns, turns);
}

void Character::ApplyStrength(int turns)
{
    m_strengthTurns = std::max(m_strengthTurns, turns);
}

void Character::AdvanceBuffTurn()
{
    m_stoneSkinTurns = std::max(0, m_stoneSkinTurns - 1);
    m_strengthTurns = std::max(0, m_strengthTurns - 1);
}

void Character::AdvanceStrengthTurn()
{
    m_strengthTurns = std::max(0, m_strengthTurns - 1);
}

void Character::AdvanceStoneSkinTurn()
{
    m_stoneSkinTurns = std::max(0, m_stoneSkinTurns - 1);
}

int Character::GetHitChance(AttackSkill skill) const
{
    switch (skill)
    {
    case AttackSkill::eBasic:
        return std::min(
            100,
            BASIC_ATTACK_HIT_CHANCE
                + GetBasicHitChanceBonus()
                + (m_basicAccuracyUpgraded ? ACCURACY_UPGRADE_AMOUNT : 0));
    case AttackSkill::eStrong:
        return std::min(
            100,
            STRONG_ATTACK_HIT_CHANCE
                + GetStrongHitChanceBonus()
                + (m_strongAccuracyUpgraded ? ACCURACY_UPGRADE_AMOUNT : 0));
    case AttackSkill::eSuper:
        return 100;
    }
    return 0;
}

int Character::RollAttackDamage(
    AttackSkill skill,
    std::mt19937& randomEngine) const
{
    const int baseDamage = GetAttackDamage();
    std::uniform_int_distribution<int> damageDistribution{
        std::max(1, baseDamage - DAMAGE_VARIANCE),
        baseDamage + DAMAGE_VARIANCE
    };
    const int damage = damageDistribution(randomEngine);
    const int strengthBonus = m_strengthTurns > 0
        ? STRENGTH_POTION_DAMAGE
        : 0;
    switch (skill)
    {
    case AttackSkill::eBasic:
        return damage + strengthBonus;
    case AttackSkill::eStrong:
        return (damage * STRONG_ATTACK_DAMAGE_PERCENT + 50) / 100 + strengthBonus;
    case AttackSkill::eSuper:
        return damage * SUPER_ATTACK_DAMAGE_PERCENT / 100 + strengthBonus;
    }
    return damage;
}

int Character::GetSuperAttackKills() const
{
    return m_superAttackKills;
}

int Character::GetSuperAttackKillsRequired() const
{
    return SUPER_ATTACK_KILLS_REQUIRED - (m_superChargeUpgraded ? 1 : 0);
}

bool Character::IsSuperAttackReady() const
{
    return m_superAttackKills >= GetSuperAttackKillsRequired();
}

bool Character::CanApplyUpgrade(SkillUpgrade upgrade) const
{
    if (m_skillPoints <= 0)
    {
        return false;
    }

    switch (upgrade)
    {
    case SkillUpgrade::eHealth:
        return m_healthUpgradeCount < MAX_HEALTH_UPGRADES;
    case SkillUpgrade::eDamage:
        return m_damageUpgradeCount < MAX_DAMAGE_UPGRADES;
    case SkillUpgrade::eBasicAccuracy:
        return !m_basicAccuracyUpgraded;
    case SkillUpgrade::eStrongAccuracy:
        return !m_strongAccuracyUpgraded;
    case SkillUpgrade::eSuperCharge:
        return !m_superChargeUpgraded;
    case SkillUpgrade::eEvasion:
        return m_evasionUpgradeCount < MAX_EVASION_UPGRADES;
    case SkillUpgrade::eDefense:
        return m_defenseUpgradeCount < MAX_DEFENSE_UPGRADES;
    }
    return false;
}

std::string_view Character::GetUpgradeName(SkillUpgrade upgrade)
{
    switch (upgrade)
    {
    case SkillUpgrade::eHealth:
        return "Увеличить здоровье";
    case SkillUpgrade::eDamage:
        return "Увеличить урон";
    case SkillUpgrade::eBasicAccuracy:
        return "Улучшить точность обычной атаки";
    case SkillUpgrade::eStrongAccuracy:
        return "Улучшить точность сильной атаки";
    case SkillUpgrade::eSuperCharge:
        return "Ускорить заряд суперудара";
    case SkillUpgrade::eEvasion:
        return "Увеличить изворотливость";
    case SkillUpgrade::eDefense:
        return "Увеличить защиту";
    }
    return {};
}

int Character::AddExperience(int amount)
{
    m_experience += std::max(0, amount);
    int levelsGained = 0;
    while (m_experience >= m_experienceToNextLevel)
    {
        m_experience -= m_experienceToNextLevel;
        m_experienceToNextLevel += XP_LEVEL_THRESHOLD_INCREASE;
        ++m_level;
        ++m_skillPoints;
        ++levelsGained;
    }
    return levelsGained;
}

bool Character::ApplyUpgrade(SkillUpgrade upgrade)
{
    if (!CanApplyUpgrade(upgrade))
    {
        return false;
    }

    switch (upgrade)
    {
    case SkillUpgrade::eHealth:
        ++m_healthUpgradeCount;
        m_maxHealth += HEALTH_UPGRADE_AMOUNT;
        m_health += HEALTH_UPGRADE_AMOUNT;
        break;
    case SkillUpgrade::eDamage:
        ++m_damageUpgradeCount;
        break;
    case SkillUpgrade::eBasicAccuracy:
        m_basicAccuracyUpgraded = true;
        break;
    case SkillUpgrade::eStrongAccuracy:
        m_strongAccuracyUpgraded = true;
        break;
    case SkillUpgrade::eSuperCharge:
        m_superChargeUpgraded = true;
        m_superAttackKills = std::min(
            m_superAttackKills,
            GetSuperAttackKillsRequired());
        break;
    case SkillUpgrade::eEvasion:
        ++m_evasionUpgradeCount;
        break;
    case SkillUpgrade::eDefense:
        ++m_defenseUpgradeCount;
        break;
    }
    --m_skillPoints;
    return true;
}

bool Character::RegisterMonsterKill()
{
    if (IsSuperAttackReady())
    {
        return false;
    }

    ++m_superAttackKills;
    if (m_superAttackKills > GetSuperAttackKillsRequired())
    {
        m_superAttackKills = GetSuperAttackKillsRequired();
    }
    return IsSuperAttackReady();
}

bool Character::ConsumeSuperAttackCharge()
{
    if (!IsSuperAttackReady())
    {
        return false;
    }

    m_superAttackKills = 0;
    return true;
}

bool Character::IsAlive() const
{
    return m_health > 0;
}

int Character::TakeDamage(int amount)
{
    const int damage = std::max(0, amount);
    const int actualDamage = std::min(m_health, damage);
    m_health -= actualDamage;
    return actualDamage;
}

int Character::Heal(int amount)
{
    const int healing = std::max(0, amount);
    const int actualHealing = std::min(m_maxHealth - m_health, healing);
    m_health += actualHealing;
    return actualHealing;
}

void Character::AddPotion(int healingAmount)
{
    m_inventory.AddPotion(healingAmount);
}

void Character::AddPotion(PotionType type)
{
    m_inventory.AddPotion(type);
}

bool Character::UsePotion()
{
    return m_inventory.UsePotion(*this);
}

bool Character::UsePotion(PotionType type)
{
    return m_inventory.UsePotion(*this, type);
}

int Character::GetPotionCount() const
{
    return m_inventory.GetPotionCount();
}

int Character::GetPotionCount(PotionType type) const
{
    return m_inventory.GetPotionCount(type);
}

Warrior::Warrior()
    : Character{ "Воин", WARRIOR_HEALTH }
{
}

std::string_view Warrior::GetClassName() const
{
    return "Воин";
}

std::string_view Warrior::GetClassDescription() const
{
    return "Выносливый боец ближнего боя";
}

int Warrior::GetAttackDamage() const
{
    return WARRIOR_DAMAGE + GetDamageBonus();
}

int Warrior::GetBaseEvasionBonus() const
{
    return 0;
}

std::string_view Warrior::GetAttackName(AttackSkill skill) const
{
    switch (skill)
    {
    case AttackSkill::eBasic:
        return "Рубящий удар";
    case AttackSkill::eStrong:
        return "Сокрушительный удар";
    case AttackSkill::eSuper:
        return "Удар титана";
    }
    return {};
}

Mage::Mage()
    : Character{ "Маг", MAGE_HEALTH }
{
}

std::string_view Mage::GetClassName() const
{
    return "Маг";
}

std::string_view Mage::GetClassDescription() const
{
    return "Сбалансированный маг дальнего боя, уклонение +5%";
}

int Mage::GetAttackDamage() const
{
    return MAGE_DAMAGE + GetDamageBonus();
}

int Mage::GetBaseEvasionBonus() const
{
    return 5;
}

std::string_view Mage::GetAttackName(AttackSkill skill) const
{
    switch (skill)
    {
    case AttackSkill::eBasic:
        return "Магическая стрела";
    case AttackSkill::eStrong:
        return "Огненный шар";
    case AttackSkill::eSuper:
        return "Метеоритный дождь";
    }
    return {};
}

Rogue::Rogue()
    : Character{ "Разбойник", ROGUE_HEALTH - 20 }
{
}

std::string_view Rogue::GetClassName() const
{
    return "Разбойник";
}

std::string_view Rogue::GetClassDescription() const
{
    return "Скоростной удар с высоким уроном, уклонение +10%";
}

int Rogue::GetAttackDamage() const
{
    return ROGUE_DAMAGE + GetDamageBonus();
}

int Rogue::GetBaseEvasionBonus() const
{
    return 10;
}

std::string_view Rogue::GetAttackName(AttackSkill skill) const
{
    switch (skill)
    {
    case AttackSkill::eBasic:
        return "Быстрый выпад";
    case AttackSkill::eStrong:
        return "Коварный удар";
    case AttackSkill::eSuper:
        return "Смертельный выпад";
    }
    return {};
}

Paladin::Paladin()
    : Character{ "Паладин", 140 }
{
}
std::string_view Paladin::GetClassName() const { return "Паладин"; }
std::string_view Paladin::GetClassDescription() const
{
    return "Живучий защитник, снижает входящий урон на 2";
}
int Paladin::GetAttackDamage() const { return 7 + GetDamageBonus(); }
int Paladin::GetDamageReduction() const
{
    return 2 + GetDefenseUpgradeReduction();
}
int Paladin::GetBaseEvasionBonus() const { return 0; }
std::string_view Paladin::GetAttackName(AttackSkill skill) const
{
    switch (skill)
    {
    case AttackSkill::eBasic: return "Священный удар";
    case AttackSkill::eStrong: return "Щит праведника";
    case AttackSkill::eSuper: return "Божественный суд";
    }
    return {};
}

Ranger::Ranger()
    : Character{ "Следопыт", 75 }
{
}
std::string_view Ranger::GetClassName() const { return "Следопыт"; }
std::string_view Ranger::GetClassDescription() const
{
    return "Меткий стрелок, обычная атака точнее на 10%";
}
int Ranger::GetAttackDamage() const { return 11 + GetDamageBonus(); }
int Ranger::GetBasicHitChanceBonus() const { return 10; }
int Ranger::GetBaseEvasionBonus() const { return 5; }
std::string_view Ranger::GetAttackName(AttackSkill skill) const
{
    switch (skill)
    {
    case AttackSkill::eBasic: return "Меткий выстрел";
    case AttackSkill::eStrong: return "Град стрел";
    case AttackSkill::eSuper: return "Выстрел охотника";
    }
    return {};
}

Berserker::Berserker()
    : Character{ "Берсерк", 85 }
{
}
std::string_view Berserker::GetClassName() const { return "Берсерк"; }
std::string_view Berserker::GetClassDescription() const
{
    return "При HP ниже половины наносит на 3 урона больше";
}
int Berserker::GetAttackDamage() const
{
    const int healthPenalty = GetHealth() < GetMaxHealth() / 2 ? 3 : 0;
    return 13 + GetDamageBonus() + healthPenalty;
}
int Berserker::GetBaseEvasionBonus() const { return 0; }
std::string_view Berserker::GetAttackName(AttackSkill skill) const
{
    switch (skill)
    {
    case AttackSkill::eBasic: return "Бешеный рубеж";
    case AttackSkill::eStrong: return "Разрывной удар";
    case AttackSkill::eSuper: return "Ярость предков";
    }
    return {};
}

Cleric::Cleric()
    : Character{ "Клирик", 110 }
{
}
std::string_view Cleric::GetClassName() const { return "Клирик"; }
std::string_view Cleric::GetClassDescription() const
{
    return "Зелья восстанавливают на 10 HP больше";
}
int Cleric::GetAttackDamage() const { return 9 + GetDamageBonus(); }
int Cleric::GetPotionHealingBonus() const { return 10; }
int Cleric::GetBaseEvasionBonus() const { return 0; }
std::string_view Cleric::GetAttackName(AttackSkill skill) const
{
    switch (skill)
    {
    case AttackSkill::eBasic: return "Рассветный луч";
    case AttackSkill::eStrong: return "Кара небес";
    case AttackSkill::eSuper: return "Священное сияние";
    }
    return {};
}

Necromancer::Necromancer()
    : Character{ "Некромант", 70 }
{
}
std::string_view Necromancer::GetClassName() const { return "Некромант"; }
std::string_view Necromancer::GetClassDescription() const
{
    return "Получает с врагов на 5% монет больше";
}
int Necromancer::GetAttackDamage() const { return 11 + GetDamageBonus(); }
int Necromancer::GetCoinBonus() const { return 5; }
int Necromancer::GetBaseEvasionBonus() const { return 5; }
std::string_view Necromancer::GetAttackName(AttackSkill skill) const
{
    switch (skill)
    {
    case AttackSkill::eBasic: return "Костяной снаряд";
    case AttackSkill::eStrong: return "Мрак могил";
    case AttackSkill::eSuper: return "Армия теней";
    }
    return {};
}

Assassin::Assassin()
    : Character{ "Ассасин", 65 }
{
}
std::string_view Assassin::GetClassName() const { return "Ассасин"; }
std::string_view Assassin::GetClassDescription() const
{
    return "Сильная атака точнее на 10%, уклонение +15%";
}
int Assassin::GetAttackDamage() const { return 14 + GetDamageBonus(); }
int Assassin::GetStrongHitChanceBonus() const { return 10; }
int Assassin::GetBaseEvasionBonus() const { return 15; }
std::string_view Assassin::GetAttackName(AttackSkill skill) const
{
    switch (skill)
    {
    case AttackSkill::eBasic: return "Тихий клинок";
    case AttackSkill::eStrong: return "Удар в спину";
    case AttackSkill::eSuper: return "Тень смерти";
    }
    return {};
}

Druid::Druid()
    : Character{ "Друид", 115 }
{
}
std::string_view Druid::GetClassName() const { return "Друид"; }
std::string_view Druid::GetClassDescription() const
{
    return "Монеты врагов +2%, уклонение +5%";
}
int Druid::GetAttackDamage() const { return 9 + GetDamageBonus(); }
int Druid::GetCoinBonus() const { return 2; }
int Druid::GetBaseEvasionBonus() const { return 5; }
std::string_view Druid::GetAttackName(AttackSkill skill) const
{
    switch (skill)
    {
    case AttackSkill::eBasic: return "Шипы лозы";
    case AttackSkill::eStrong: return "Удар медведя";
    case AttackSkill::eSuper: return "Гнев природы";
    }
    return {};
}

}
