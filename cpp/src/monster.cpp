#include "monster.hpp"

#include "character.hpp"
#include "game_constants.hpp"

#include <algorithm>
#include <random>
#include <stdexcept>

namespace dnd
{

namespace
{

int ScaleEnemyStat(int stat, int statPercent)
{
    if (statPercent < 100 || statPercent > 200)
    {
        throw std::invalid_argument{
            "Множитель характеристик монстров должен быть от 100 до 200%"
        };
    }
    return std::max(1, (stat * statPercent + 50) / 100);
}

}

Monster::Monster(
    int health,
    int attackDamage,
    int experienceReward,
    int coinReward,
    int statPercent)
    : m_health{ ScaleEnemyStat(health, statPercent) }
    , m_attackDamage{ ScaleEnemyStat(attackDamage, statPercent) }
    , m_experienceReward{ experienceReward }
    , m_coinReward{ coinReward }
{
}

int Monster::GetHealth() const
{
    return m_health;
}

bool Monster::IsAlive() const
{
    return m_health > 0;
}

int Monster::GetAttackDamage() const
{
    return m_attackDamage;
}

int Monster::GetExperienceReward() const
{
    return m_experienceReward;
}

int Monster::GetCoinReward() const
{
    return m_coinReward;
}

bool Monster::DropsPotion(std::mt19937& randomEngine) const
{
    if (m_experienceReward == 0)
    {
        return false;
    }

    std::uniform_int_distribution<int> dropDistribution{ 1, 100 };
    return dropDistribution(randomEngine) <= POTION_DROP_CHANCE;
}

int Monster::TakeDamage(int amount)
{
    const int damage = std::max(0, amount);
    const int actualDamage = std::min(m_health, damage);
    m_health -= actualDamage;
    return actualDamage;
}

int Monster::RollAttackDamage(std::mt19937& randomEngine) const
{
    const int baseDamage = GetAttackDamage();
    std::uniform_int_distribution<int> damageDistribution{
        std::max(1, baseDamage - DAMAGE_VARIANCE),
        baseDamage + DAMAGE_VARIANCE
    };
    return damageDistribution(randomEngine);
}

int Monster::Attack(Character& target, std::mt19937& randomEngine) const
{
    if (target.TryEvade(randomEngine))
    {
        return 0;
    }

    int damage = RollAttackDamage(randomEngine);
    damage = std::max(0, damage - target.GetDamageReduction());
    damage = std::max(0, damage
        - (target.GetStoneSkinTurns() > 0 ? STONE_SKIN_REDUCTION : 0));
    target.AdvanceStoneSkinTurn();
    return target.TakeDamage(damage);
}

Goblin::Goblin(int statPercent)
    : Monster{
        GOBLIN_HEALTH,
        GOBLIN_DAMAGE,
        WEAK_MONSTER_EXPERIENCE,
        WEAK_MONSTER_COINS,
        statPercent
    }
{
}

std::string_view Goblin::GetName() const
{
    return "Гоблин";
}

Skeleton::Skeleton(int statPercent)
    : Monster{
        SKELETON_HEALTH,
        SKELETON_DAMAGE,
        MEDIUM_MONSTER_EXPERIENCE,
        MEDIUM_MONSTER_COINS,
        statPercent
    }
{
}

std::string_view Skeleton::GetName() const
{
    return "Скелет";
}

Orc::Orc(int statPercent)
    : Monster{
        ORC_HEALTH,
        ORC_DAMAGE,
        STRONG_MONSTER_EXPERIENCE,
        STRONG_MONSTER_COINS,
        statPercent
    }
{
}

std::string_view Orc::GetName() const
{
    return "Орк";
}

DungeonBoss::DungeonBoss(int healthOrStatPercent)
    : Monster{
        healthOrStatPercent == 110
            ? 150
            : (healthOrStatPercent == 130 ? 170 : 120),
        BOSS_DAMAGE,
        0,
        0,
        100
    }
{
}

std::string_view DungeonBoss::GetName() const
{
    return "Хранитель подземелья";
}

Slime::Slime(int statPercent)
    : Monster{
        SLIME_HEALTH,
        SLIME_DAMAGE,
        SLIME_EXPERIENCE,
        SLIME_COINS,
        statPercent
    }
{
}
std::string_view Slime::GetName() const { return "Слизень"; }

Wolf::Wolf(int statPercent)
    : Monster{
        WOLF_HEALTH,
        WOLF_DAMAGE,
        WOLF_EXPERIENCE,
        WOLF_COINS,
        statPercent
    }
{
}
std::string_view Wolf::GetName() const { return "Волк"; }

Bandit::Bandit(int statPercent)
    : Monster{
        BANDIT_HEALTH,
        BANDIT_DAMAGE,
        BANDIT_EXPERIENCE,
        BANDIT_COINS,
        statPercent
    }
{
}
std::string_view Bandit::GetName() const { return "Бандит"; }

Wraith::Wraith(int statPercent)
    : Monster{
        WRAITH_HEALTH,
        WRAITH_DAMAGE,
        WRAITH_EXPERIENCE,
        WRAITH_COINS,
        statPercent
    }
{
}
std::string_view Wraith::GetName() const { return "Призрак"; }

Troll::Troll(int statPercent)
    : Monster{
        TROLL_HEALTH,
        TROLL_DAMAGE,
        TROLL_EXPERIENCE,
        TROLL_COINS,
        statPercent
    }
{
}
std::string_view Troll::GetName() const { return "Тролль"; }

Demon::Demon(int statPercent)
    : Monster{
        DEMON_HEALTH,
        DEMON_DAMAGE,
        DEMON_EXPERIENCE,
        DEMON_COINS,
        statPercent
    }
{
}
std::string_view Demon::GetName() const { return "Демон"; }

MiniBoss::MiniBoss(int healthOrStatPercent)
    : Monster{
        healthOrStatPercent == 110
            ? 110
            : (healthOrStatPercent == 130 ? 130 : 90),
        MINI_BOSS_DAMAGE,
        MINI_BOSS_EXPERIENCE,
        MINI_BOSS_COINS,
        100
    }
{
}
std::string_view MiniBoss::GetName() const { return "Страж глубин"; }

GiantRat::GiantRat(int statPercent)
    : Monster{
        RAT_HEALTH,
        RAT_DAMAGE,
        RAT_EXPERIENCE,
        RAT_COINS,
        statPercent
    }
{
}
std::string_view GiantRat::GetName() const { return "Крыса-мутант"; }

Cultist::Cultist(int statPercent)
    : Monster{
        CULTIST_HEALTH,
        CULTIST_DAMAGE,
        CULTIST_EXPERIENCE,
        CULTIST_COINS,
        statPercent
    }
{
}
std::string_view Cultist::GetName() const { return "Культист"; }

Dragon::Dragon(int statPercent)
    : Monster{
        DRAGON_HEALTH,
        DRAGON_DAMAGE,
        DRAGON_EXPERIENCE,
        DRAGON_COINS,
        statPercent
    }
{
}
std::string_view Dragon::GetName() const { return "Дракон"; }

std::unique_ptr<Monster> CreateRandomMonster(
    std::mt19937& randomEngine,
    int statPercent)
{
    std::uniform_int_distribution<int> typeDistribution{ 0, 11 };
    switch (typeDistribution(randomEngine))
    {
    case 0:
        return std::make_unique<Goblin>(statPercent);
    case 1:
        return std::make_unique<Slime>(statPercent);
    case 2:
        return std::make_unique<Wolf>(statPercent);
    case 3:
        return std::make_unique<Skeleton>(statPercent);
    case 4:
        return std::make_unique<Bandit>(statPercent);
    case 5:
        return std::make_unique<Wraith>(statPercent);
    case 6:
        return std::make_unique<Orc>(statPercent);
    case 7:
        return std::make_unique<Troll>(statPercent);
    case 8:
        return std::make_unique<Demon>(statPercent);
    case 9:
        return std::make_unique<GiantRat>(statPercent);
    case 10:
        return std::make_unique<Cultist>(statPercent);
    default:
        return std::make_unique<Dragon>(statPercent);
    }
}

}
