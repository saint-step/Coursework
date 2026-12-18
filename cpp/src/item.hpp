#pragma once

#include "game_constants.hpp"

#include <string>
#include <string_view>

namespace dnd {

class Item {
public:
    enum class Type {
        eWeapon,
        ePotion,
    };

private:
    static int m_createdCount;

    std::string m_name;
    Type m_type;
    int m_damage;
    int m_heal;

public:
    Item(std::string_view name, Type type, int damage = NO_DAMAGE, int heal = NO_HEAL);

    Item();
    ~Item() noexcept = default;

    [[nodiscard]] std::string_view GetName() const;
    [[nodiscard]] int GetDamage() const;
    [[nodiscard]] int GetHeal() const;
    [[nodiscard]] Type GetType() const;
    [[nodiscard]] static int GetCreatedCount();

    void Print() const;
};
}