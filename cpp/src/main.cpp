#include <windows.h>
#include <array>
#include <iostream>
#include <memory>
#include <string>

#include "character.hpp"
#include "character_roster.hpp"
#include "item.hpp"
#include "item_search.hpp"
#include "percent.hpp"
#include "rubles.hpp"

using namespace dnd;

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::cout << "Перегрузка поиска:\n";
    const std::array<Item, 3> items{
        Item{ "Стальной меч", Item::Type::eWeapon, 15, 0 },
        Item{ "Зелье лечения", Item::Type::ePotion, 0, 20 },
        Item{ "Кинжал", Item::Type::eWeapon, 8, 0 }
    };
    const Item* foundByName = FindItem(items, "Стальной меч");
    const Item* foundByType = FindItem(items, Item::Type::ePotion);
    std::cout << "По названию: " << (foundByName != nullptr ? foundByName->GetName() : "не найден") << "\n";
    std::cout << "По типу: " << (foundByType != nullptr ? foundByType->GetName() : "не найден") << "\n";

    std::cout << "\nПерегрузка операторов:\n";
    const Rubles sum1{ 10 };
    const Rubles deposit{ 250, 50 };
    Rubles total = sum1 * 12 + deposit;
    total += Rubles{ 0, 99 };
    std::cout << "Итог: " << total << "\n";
    std::cout << std::boolalpha << "Меньше: " << (sum1 < deposit)
              << ", равны: " << (sum1 == Rubles{ 10, 0 }) << "\n";
    Rubles multiplied = sum1;
    multiplied *= 3;
    std::cout << "Через *=: " << multiplied << "\n";

    std::cout << "\nВывод наследника через базовый класс:\n";
    Warrior hero{ "Сир Степан", 80, 15 };
    const BaseCharacter& baseHero = hero;
    std::cout << baseHero << "\n";

    std::cout << "\nШаблонная функция Percent:\n";
    std::cout << Percent(3, 12) << "%\n";
    std::cout << Percent(1.5, 6.0) << "%\n";
    // Percent(std::string{ "3" }, std::string{ "12" }); // не подходит под Numeric

    std::cout << "\nШаблонный список персонажей:\n";
    CharacterRoster<Warrior> warriors;
    warriors.Add(std::make_unique<Warrior>("Воин", 100, 15));
    std::cout << "Воинов: " << warriors.Size() << "\n";
    warriors.UseAll();
    CharacterRoster<Mage> mages;
    mages.Add(std::make_unique<Mage>("Маг", 80, 20));
    std::cout << "Магов: " << mages.Size() << "\n";
    mages.UseAll();

    return 0;
}
