#include <windows.h>
#include <exception>
#include <iostream>
#include <memory>

#include "attack_behavior.hpp"
#include "character.hpp"
#include "game_exception.hpp"
#include "item.hpp"

using namespace dnd;

void UseSpecialAction(const ICharacterAction& action)
{
    action.UseSpecialAction();
}

void TryUseSpecialAction(const BaseCharacter& character)
{
    const auto* action = dynamic_cast<const ICharacterAction*>(&character);
    if (action != nullptr)
    {
        UseSpecialAction(*action);
    }
    else
    {
        std::cout << character.GetName() << " не умеет выполнять особое действие\n";
    }
}

void TryAttack(const CombatSystem& combat, const BaseCharacter& character, const Item& weapon)
{
    try
    {
        combat.Attack(character, weapon);
    }
    catch (const GameRuleException& error)
    {
        std::cout << "Нарушено правило: " << error.what() << "\n";
    }
    catch (const std::exception& error)
    {
        std::cout << "Ошибка: " << error.what() << "\n";
    }
}

void TryHeal(BaseCharacter& character, const Item& potion)
{
    try
    {
        character.Heal(potion);
    }
    catch (const GameRuleException& error)
    {
        std::cout << "Нарушено правило: " << error.what() << "\n";
    }
    catch (const std::exception& error)
    {
        std::cout << "Ошибка: " << error.what() << "\n";
    }
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Item sword{ "Стальной меч", Item::Type::eWeapon, 15, 0 };
    Item potion{ "Зелье лечения", Item::Type::ePotion, 0, 20 };
    Warrior hero{ "Сир Степан", 80, 15 };
    Mage mage{ "Гендальф", 75, 25 };

    std::cout << "Раннее связывание: " << hero.GetKind() << "\n";
    const BaseCharacter& baseHero = hero;
    std::cout << "Через BaseCharacter, невиртуальный метод: " << baseHero.GetKind() << "\n";
    std::cout << "Через BaseCharacter, виртуальный метод: " << baseHero.Describe() << "\n";

    std::cout << "\nРабота через интерфейс:\n";
    UseSpecialAction(hero);
    UseSpecialAction(mage);

    std::cout << "\nПроверка интерфейса через dynamic_cast:\n";
    TryUseSpecialAction(baseHero);

    std::cout << "\nКонфигурирование атаки:\n";
    CombatSystem combat{ std::make_unique<NormalAttackBehavior>() };
    TryAttack(combat, hero, sword);
    combat.SetBehavior(std::make_unique<StrongAttackBehavior>());
    TryAttack(combat, hero, sword);

    std::cout << "\nПроверки правил и исключения:\n";
    TryAttack(combat, hero, potion);
    TryHeal(hero, potion);

    return 0;
}
