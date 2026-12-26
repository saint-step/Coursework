#pragma once

#include <memory>
#include <random>
#include <string_view>

namespace dnd
{

class Character;

class Monster
{
private:
    int m_health;
    int m_attackDamage;
    int m_experienceReward;
    int m_coinReward;

protected:
    Monster(
        int health,
        int attackDamage,
        int experienceReward,
        int coinReward,
        int statPercent);

public:
    virtual ~Monster() noexcept = default;

    [[nodiscard]] int GetHealth() const;
    [[nodiscard]] bool IsAlive() const;
    [[nodiscard]] virtual std::string_view GetName() const = 0;
    [[nodiscard]] int GetAttackDamage() const;
    [[nodiscard]] int GetExperienceReward() const;
    [[nodiscard]] int GetCoinReward() const;
    [[nodiscard]] bool DropsPotion(std::mt19937& randomEngine) const;

    int TakeDamage(int amount);
    [[nodiscard]] int RollAttackDamage(std::mt19937& randomEngine) const;
    int Attack(Character& target, std::mt19937& randomEngine) const;
};

class Goblin final : public Monster
{
public:
    explicit Goblin(int statPercent = 100);
    [[nodiscard]] std::string_view GetName() const override;
};

class Skeleton final : public Monster
{
public:
    explicit Skeleton(int statPercent = 100);
    [[nodiscard]] std::string_view GetName() const override;
};

class Orc final : public Monster
{
public:
    explicit Orc(int statPercent = 100);
    [[nodiscard]] std::string_view GetName() const override;
};

class DungeonBoss final : public Monster
{
public:
    explicit DungeonBoss(int healthOrStatPercent = 100);
    [[nodiscard]] std::string_view GetName() const override;
};

class Slime final : public Monster
{
public:
    explicit Slime(int statPercent = 100);
    [[nodiscard]] std::string_view GetName() const override;
};

class Wolf final : public Monster
{
public:
    explicit Wolf(int statPercent = 100);
    [[nodiscard]] std::string_view GetName() const override;
};

class Bandit final : public Monster
{
public:
    explicit Bandit(int statPercent = 110);
    [[nodiscard]] std::string_view GetName() const override;
};

class Wraith final : public Monster
{
public:
    explicit Wraith(int statPercent = 110);
    [[nodiscard]] std::string_view GetName() const override;
};

class Troll final : public Monster
{
public:
    explicit Troll(int statPercent = 120);
    [[nodiscard]] std::string_view GetName() const override;
};

class Demon final : public Monster
{
public:
    explicit Demon(int statPercent = 120);
    [[nodiscard]] std::string_view GetName() const override;
};

class MiniBoss final : public Monster
{
public:
    explicit MiniBoss(int healthOrStatPercent = 100);
    [[nodiscard]] std::string_view GetName() const override;
};

class GiantRat final : public Monster
{
public:
    explicit GiantRat(int statPercent = 100);
    [[nodiscard]] std::string_view GetName() const override;
};

class Cultist final : public Monster
{
public:
    explicit Cultist(int statPercent = 100);
    [[nodiscard]] std::string_view GetName() const override;
};

class Dragon final : public Monster
{
public:
    explicit Dragon(int statPercent = 100);
    [[nodiscard]] std::string_view GetName() const override;
};

[[nodiscard]] std::unique_ptr<Monster> CreateRandomMonster(
    std::mt19937& randomEngine,
    int statPercent = 100);

}
