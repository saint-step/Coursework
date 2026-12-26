#pragma once

#include "character.hpp"
#include "console_ui.hpp"
#include "dungeon.hpp"

#include <memory>
#include <optional>
#include <random>
#include <string_view>

namespace dnd
{

class Game
{
private:
    bool m_inputClosed{ false };
    std::unique_ptr<Character> m_hero;
    std::unique_ptr<Dungeon> m_dungeon;
    ConsoleUI m_ui;
    std::mt19937 m_randomEngine{ std::random_device{}() };

    [[nodiscard]] std::optional<int> ReadInteger(
        std::string_view prompt, int minimum, int maximum);
    bool StartGame();
    bool PlayDungeon(Character& hero, Dungeon& dungeon);
    bool InspectRoom(Character& hero, Dungeon& dungeon, bool& victory);
    bool Fight(Character& hero, Dungeon& dungeon, bool& victory);
    bool RewardMonsterKill(Character& hero, const Monster& monster);
    bool SpendSkillPoint(Character& hero);
    bool OpenShop(Character& hero);
    void DrinkPotion(Character& hero);
    bool Move(Character& hero, Dungeon& dungeon);

public:
    void Run();
};

}
