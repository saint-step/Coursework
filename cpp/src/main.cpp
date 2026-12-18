#include <windows.h>
#include <array>
#include <iostream>
#include <memory>
#include <string>

#include "character.hpp"
#include "character_roster.hpp"
#include "game_constants.hpp"
#include "item.hpp"
#include "item_search.hpp"
#include "percent.hpp"
#include "rubles.hpp"

using namespace dnd;

namespace
{
constexpr int SWORD_DAMAGE{ 15 };
constexpr int POTION_HEAL{ 20 };
constexpr int DAGGER_DAMAGE{ 8 };
constexpr int PRICE{ 10 };
constexpr int DEPOSIT{ 250 };
constexpr int DEPOSIT_KOPECKS{ 50 };
constexpr int EXTRA_KOPECKS{ 99 };
constexpr int PURCHASES{ 12 };
constexpr int MULTIPLIER{ 3 };
constexpr int HERO_HEALTH{ 80 };
constexpr int HERO_STRENGTH{ 15 };
constexpr int PART{ 3 };
constexpr int WHOLE{ 12 };
constexpr double DECIMAL_PART{ 1.5 };
constexpr double DECIMAL_WHOLE{ 6.0 };
constexpr int MAGE_HEALTH{ 80 };
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::cout << "Перегрузка поиска:\n";
    const std::array<Item, ITEM_COUNT> items{
        Item{ "Стальной меч", Item::Type::eWeapon, SWORD_DAMAGE, NO_HEAL },
        Item{ "Зелье лечения", Item::Type::ePotion, NO_DAMAGE, POTION_HEAL },
        Item{ "Кинжал", Item::Type::eWeapon, DAGGER_DAMAGE, NO_HEAL }
    };
    const Item* foundByName = FindItem(items, "Стальной меч");
    const Item* foundByType = FindItem(items, Item::Type::ePotion);
    std::cout << "По названию: " << (foundByName != nullptr ? foundByName->GetName() : "не найден") << "\n";
    std::cout << "По типу: " << (foundByType != nullptr ? foundByType->GetName() : "не найден") << "\n";

    std::cout << "\nПерегрузка операторов:\n";
    const Rubles sum1{ PRICE };
    const Rubles deposit{ DEPOSIT, DEPOSIT_KOPECKS };
    Rubles total = sum1 * PURCHASES + deposit;
    total += Rubles{ 0, EXTRA_KOPECKS };
    std::cout << "Итог: " << total << "\n";
    std::cout << std::boolalpha << "Меньше: " << (sum1 < deposit)
              << ", равны: " << (sum1 == Rubles{ PRICE, 0 }) << "\n";
    Rubles multiplied = sum1;
    multiplied *= MULTIPLIER;
    std::cout << "Через *=: " << multiplied << "\n";

    std::cout << "\nВывод наследника через базовый класс:\n";
    Warrior hero{ "Сир Степан", HERO_HEALTH, HERO_STRENGTH };
    const BaseCharacter& baseHero = hero;
    std::cout << baseHero << "\n";

    std::cout << "\nШаблонная функция Percent:\n";
    std::cout << Percent(PART, WHOLE) << "%\n";
    std::cout << Percent(DECIMAL_PART, DECIMAL_WHOLE) << "%\n";
    // Percent(std::string{ "3" }, std::string{ "12" }); // не подходит под Numeric

    std::cout << "\nШаблонный список персонажей:\n";
    CharacterRoster<Warrior> warriors;
    warriors.Add(std::make_unique<Warrior>(
        "Воин", DEFAULT_HEALTH, DEFAULT_STRENGTH));
    std::cout << "Воинов: " << warriors.Size() << "\n";
    warriors.UseAll();
    CharacterRoster<Mage> mages;
    mages.Add(std::make_unique<Mage>(
        "Маг", MAGE_HEALTH, DEFAULT_MAGIC));
    std::cout << "Магов: " << mages.Size() << "\n";
    mages.UseAll();

    return 0;
}
