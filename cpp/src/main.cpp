#include <windows.h>
#include <array>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include "character.hpp"
#include "item.hpp"

using namespace dnd;

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Item sword{"Стальной меч", Item::Type::eWeapon, 15, 0};
    Item potion{"Зелье лечения", Item::Type::ePotion, 0, 20};

    std::cout << "Конструкторы:\n";
    Warrior bazoviy;
    Warrior stepan{"Сир Степан", 80, 15};
    stepan.PickUpItem(sword);

    std::cout << bazoviy.Describe() << "\n";
    std::cout << stepan.Describe() << "\n";

    std::cout << "\nПоверхностная копия:\n";
    Warrior poverhnostCopy{stepan};
    poverhnostCopy.PickUpItem(potion);
    std::cout << "Предметов у героя: " << stepan.GetInventorySize() << "\n";
    std::cout << "Предметов у копии: " << poverhnostCopy.GetInventorySize() << "\n";

    std::cout << "\nГлубокая копия:\n";
    std::unique_ptr<BaseCharacter> deepCopy = stepan.Clone();
    Item bigPotion{"Большое зелье ", Item::Type::ePotion, 0, 20};
    deepCopy->PickUpItem(bigPotion);
    std::cout << "Предметов у героя: " << stepan.GetInventorySize() << "\n";
    std::cout << "Предметов у клона: " << deepCopy->GetInventorySize() << "\n";

    std::cout << "\nОператор присваивания и this:\n";
    Warrior pustoi;
    Warrior& pustoiResult = (pustoi = stepan);
    std::cout << pustoiResult.Describe() << "\n";

    std::cout << "\nКонструктор перемещения:\n";
    Warrior Voin1{"Расходник", 70, 8};
    Warrior Voin2{std::move(Voin1)};
    std::cout << Voin2.Describe() << "\n";

    std::cout << "\nОперации со строкой:\n";
    const std::string stroka = "Герой: " + std::string(stepan.GetName());
    std::cout << "Имя героя: " << stroka.substr(stroka.find(": ") + 2) << "\n";

    std::cout << "\nМассив unique_ptr на BaseCharacter:\n";
    std::array<std::unique_ptr<BaseCharacter>, 2> komanda;
    komanda[0] = std::make_unique<Warrior>("Сир Василий", 100, 18);
    komanda[1] = std::make_unique<Mage>("Гендальф", 75, 25);
    for (const auto& personaj : komanda)
    {
        std::cout << personaj->Describe() << "\n";
    }

    std::cout << "\nУдаление наследника через указатель на базовый класс:\n";
    std::unique_ptr<BaseCharacter> proverka = std::make_unique<Mage>("Проверка", 50, 10);
    proverka.reset();

    std::cout << "\nСоздано предметов: " << Item::GetCreatedCount() << "\n";

    return 0;
}
