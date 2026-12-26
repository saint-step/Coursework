#include "game.hpp"

#include "game_constants.hpp"

#include <array>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>

namespace dnd
{

std::optional<int> Game::ReadInteger(
    std::string_view prompt, int minimum, int maximum)
{
    while (true)
    {
        std::cout << prompt;
        int value{};
        if (std::cin >> value)
        {
            if (value >= minimum && value <= maximum)
            {
                return value;
            }
            m_ui.Log(
                EventCategory::eError,
                "Введите число от " + std::to_string(minimum) + " до "
                    + std::to_string(maximum) + ".");
            std::cout << "\n[ОШИБКА] Введите число от " << minimum << " до " << maximum << ".\n";
            continue;
        }

        if (std::cin.eof())
        {
            m_inputClosed = true;
            return std::nullopt;
        }

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        m_ui.Log(EventCategory::eError, "Некорректный ввод. Нужно целое число.");
        std::cout << "\n[ОШИБКА] Некорректный ввод. Введите целое число.\n";
    }
}

void Game::Run()
{
    m_ui.Initialize();
    while (!m_inputClosed)
    {
        m_ui.RenderMainMenu("Выбор: ");
        const auto choice = ReadInteger("", 1, 2);
        if (!choice.has_value() || *choice == 2)
        {
            return;
        }

        if (!StartGame())
        {
            return;
        }
    }
}

bool Game::StartGame()
{
    std::cout << "\nВыберите класс:\n"
              << "1. Воин — выносливый ближний бой: 120 HP, 6-10 урона\n"
              << "2. Маг — дальний бой: 100 HP, 8-12 урона, уклонение +5%\n"
              << "3. Разбойник — высокий урон: 60 HP, 10-14 урона, уклонение +10%\n"
              << "4. Паладин — защитник: 140 HP, 5-9 урона, входящий урон -2\n"
              << "5. Следопыт — меткий стрелок: 75 HP, попадание обычной атаки +10%\n"
              << "6. Берсерк — ярость: 85 HP, урон 11-15, при HP ниже 50% урон +3\n"
              << "7. Клирик — целитель: 110 HP, урон 7-11, зелья восстанавливают на 10 HP больше\n"
              << "8. Некромант — 70 HP, 9-13 урона, монеты врагов +5%, уклонение +5%\n"
              << "9. Ассасин — 65 HP, 12-16 урона, уклонение +15%, сильная атака точнее на 10%\n"
              << "10. Друид — 115 HP, 7-11 урона, монеты врагов +2%, уклонение +5%\n";
    const auto classChoice = ReadInteger("Класс: ", 1, 10);
    if (!classChoice.has_value())
    {
        return false;
    }

    switch (*classChoice)
    {
    case 1:
        m_hero = std::make_unique<Warrior>();
        break;
    case 2:
        m_hero = std::make_unique<Mage>();
        break;
    case 3:
        m_hero = std::make_unique<Rogue>();
        break;
    case 4:
        m_hero = std::make_unique<Paladin>();
        break;
    case 5:
        m_hero = std::make_unique<Ranger>();
        break;
    case 6:
        m_hero = std::make_unique<Berserker>();
        break;
    case 7:
        m_hero = std::make_unique<Cleric>();
        break;
    case 8:
        m_hero = std::make_unique<Necromancer>();
        break;
    case 9:
        m_hero = std::make_unique<Assassin>();
        break;
    case 10:
        m_hero = std::make_unique<Druid>();
        break;
    default:
        return false;
    }

    std::cout << "\nВыберите сложность:\n"
              << "1. Нормальная — 20 комнат\n"
              << "2. Сложная — 30 комнат\n"
              << "3. Безумная — 35 комнат\n";
    const auto difficultyChoice = ReadInteger("Сложность: ", 1, 3);
    if (!difficultyChoice.has_value())
    {
        return false;
    }
    const DifficultySettings& difficulty =
        DIFFICULTY_SETTINGS[static_cast<std::size_t>(*difficultyChoice - 1)];

    for (int potion = 0; potion < difficulty.potionCount; ++potion)
    {
        m_hero->AddPotion(POTION_HEAL_AMOUNT);
    }

    m_dungeon = std::make_unique<Dungeon>(
        difficulty.roomCount,
        difficulty.monsterSpawnPercent,
        difficulty.enemyStatPercent);
    m_ui.ClearEvents();
    m_ui.Log(
        EventCategory::eInfo,
        "Выбран класс " + std::string{ m_hero->GetClassName() }
            + ". Сложность: " + std::string{ difficulty.name } + ".");
    m_ui.Log(
        EventCategory::eRoom,
        "Вход в подземелье на " + std::string{ difficulty.name }
            + " сложности. Стартовая комната безопасна.");
    return PlayDungeon(*m_hero, *m_dungeon);
}

bool Game::PlayDungeon(Character& hero, Dungeon& dungeon)
{
    bool victory = false;
    while (hero.IsAlive() && !victory)
    {
        std::vector<std::string> actions{
            "1. Осмотреться",
            "2. Выпить зелье",
            "3. Перейти через проход"
        };
        if (dungeon.GetRoom(dungeon.GetCurrentRoom().GetId()).IsShop())
        {
            actions.push_back("4. Магазин");
        }
        m_ui.RenderGame(hero, dungeon, actions, "Действие: ");
        const auto choice = ReadInteger("", 1, static_cast<int>(actions.size()));
        if (!choice.has_value())
        {
            return false;
        }

        switch (*choice)
        {
        case 1:
            if (!InspectRoom(hero, dungeon, victory))
            {
                return false;
            }
            break;
        case 2:
            DrinkPotion(hero);
            break;
        case 3:
            if (!Move(hero, dungeon))
            {
                return false;
            }
            break;
        case 4:
            if (!dungeon.GetCurrentRoom().IsShop())
            {
                break;
            }
            if (!OpenShop(hero))
            {
                return false;
            }
            break;
        default:
            break;
        }
    }

    if (!hero.IsAlive())
    {
        m_ui.Log(EventCategory::eError, "Герой пал. Игра окончена.");
    }
    else if (victory)
    {
        m_ui.Log(EventCategory::eSuccess, "Подземелье пройдено. Босс побеждён!");
    }

    if (!m_inputClosed)
    {
        m_ui.RenderResult(victory);
        std::cout << "\nНажмите Enter для выхода в главное меню.";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();
    }
    return true;
}

bool Game::InspectRoom(Character& hero, Dungeon& dungeon, bool& victory)
{
    Room& room = dungeon.GetCurrentRoom();
    room.MarkInspected();
    m_ui.Log(
        EventCategory::eRoom,
        "Осмотрена комната " + std::to_string(room.GetId() + 1) + ".");

    if (room.GetBossDirection().has_value())
    {
        m_ui.Log(
            EventCategory::eWarning,
            "Проход " + std::string{ DirectionName(*room.GetBossDirection()) }
                + " ведёт к финальному боссу.");
    }

    if (room.HasLiveMonster())
    {
        const Monster* monster = room.GetMonster();
        m_ui.Log(
            EventCategory::eCombat,
            "На вас напал " + std::string{ monster->GetName() } + ".");
        if (!Fight(hero, dungeon, victory))
        {
            return false;
        }
    }
    return true;
}

bool Game::Fight(Character& hero, Dungeon& dungeon, bool& victory)
{
    Room& room = dungeon.GetCurrentRoom();
    Monster* monster = room.GetMonster();
    if (monster == nullptr)
    {
        return true;
    }

    while (hero.IsAlive() && monster->IsAlive())
    {
        const std::string superAttackStatus = hero.IsSuperAttackReady()
            ? "ГОТОВ"
            : "заряд " + std::to_string(hero.GetSuperAttackKills()) + "/"
                + std::to_string(hero.GetSuperAttackKillsRequired());
        const std::vector<std::string> actions{
            "1. " + std::string{ hero.GetAttackName(AttackSkill::eBasic) }
                + " (" + std::to_string(hero.GetHitChance(AttackSkill::eBasic)) + "%)",
            "2. " + std::string{ hero.GetAttackName(AttackSkill::eStrong) }
                + " (" + std::to_string(hero.GetHitChance(AttackSkill::eStrong))
                + "%, урон x1,5)",
            "3. " + std::string{ hero.GetAttackName(AttackSkill::eSuper) }
                + " (" + superAttackStatus + ")",
            "4. Выпить зелье"
        };
        m_ui.RenderGame(hero, dungeon, actions, "Действие в бою: ", monster);
        const auto action = ReadInteger("", 1, 4);
        if (!action.has_value())
        {
            return false;
        }

        if (*action == 4)
        {
            DrinkPotion(hero);
            continue;
        }

        const AttackSkill skill = *action == 1
            ? AttackSkill::eBasic
            : (*action == 2 ? AttackSkill::eStrong : AttackSkill::eSuper);
        if (skill == AttackSkill::eSuper && !hero.IsSuperAttackReady())
        {
            m_ui.Log(
                EventCategory::eWarning,
                "Победите ещё "
                    + std::to_string(
                        SUPER_ATTACK_KILLS_REQUIRED - hero.GetSuperAttackKills())
                    + " врагов.");
            continue;
        }
        if (skill == AttackSkill::eSuper && !hero.ConsumeSuperAttackCharge())
        {
            m_ui.Log(EventCategory::eError, "Не удалось потратить заряд суперудара.");
            continue;
        }

        std::uniform_int_distribution<int> hitDistribution{ 1, 100 };
        const bool hit =
            hitDistribution(m_randomEngine) <= hero.GetHitChance(skill);
        if (hit)
        {
            const int damage =
                monster->TakeDamage(hero.RollAttackDamage(skill, m_randomEngine));
            hero.AdvanceStrengthTurn();
            m_ui.Log(
                EventCategory::eCombat,
                std::string{ hero.GetName() } + " применяет «"
                    + std::string{ hero.GetAttackName(skill) } + "» и наносит "
                    + std::to_string(damage) + " урона.");
        }
        else
        {
            m_ui.Log(
                EventCategory::eWarning,
                std::string{ hero.GetName() } + " промахивается: «"
                    + std::string{ hero.GetAttackName(skill) } + "».");
        }

        if (!monster->IsAlive())
        {
            m_ui.Log(
                EventCategory::eSuccess,
                std::string{ monster->GetName() } + " побеждён.");
            if (!room.IsBossRoom() && !RewardMonsterKill(hero, *monster))
            {
                return false;
            }
            break;
        }

        const int receivedDamage = monster->Attack(hero, m_randomEngine);
        if (receivedDamage == 0)
        {
            m_ui.Log(
                EventCategory::eSuccess,
                std::string{ hero.GetName() } + " увернулся от атаки "
                    + std::string{ monster->GetName() } + ".");
        }
        else
        {
            m_ui.Log(
                EventCategory::eCombat,
                std::string{ monster->GetName() } + " наносит герою "
                    + std::to_string(receivedDamage) + " урона.");
        }
    }

    if (!hero.IsAlive())
    {
        m_ui.Log(EventCategory::eError, "Здоровье героя опустилось до нуля.");
        return true;
    }

    if (room.IsBossRoom())
    {
        victory = true;
        m_ui.Log(EventCategory::eSuccess, "Финальный босс побеждён!");
    }

    return true;
}

bool Game::RewardMonsterKill(Character& hero, const Monster& monster)
{
    const int experience = monster.GetExperienceReward();
    const int levelsGained = hero.AddExperience(experience);
    m_ui.Log(
        EventCategory::eSuccess,
        "Получено опыта: " + std::to_string(experience) + ".");
    const int coinAmount = (monster.GetCoinReward()
        * (100 + hero.GetCoinBonus()) + 50) / 100;
    hero.AddCoins(coinAmount);
    m_ui.Log(
        EventCategory::eSuccess,
        "Получено монет: " + std::to_string(coinAmount) + ".");

    if (hero.RegisterMonsterKill())
    {
        m_ui.Log(EventCategory::eSuccess, "Суперудар заряжен!");
    }

    for (int level = 0; level < levelsGained; ++level)
    {
        m_ui.Log(
            EventCategory::eSuccess,
            "Новый уровень: " + std::to_string(hero.GetLevel() - levelsGained + level + 1)
                + "! Получено очко навыков.");
        if (!SpendSkillPoint(hero))
        {
            return false;
        }
    }

    if (monster.DropsPotion(m_randomEngine))
    {
        std::uniform_int_distribution<int> potionDistribution{ 1, 5 };
        switch (potionDistribution(m_randomEngine))
        {
        case 1:
            hero.AddPotion(PotionType::eSmallHealth);
            m_ui.Log(EventCategory::eHealing, "Монстр оставил малое зелье здоровья.");
            break;
        case 2:
            hero.AddPotion(PotionType::eMediumHealth);
            m_ui.Log(EventCategory::eHealing, "Монстр оставил среднее зелье здоровья.");
            break;
        case 3:
            hero.AddPotion(PotionType::eLargeHealth);
            m_ui.Log(EventCategory::eHealing, "Монстр оставил большое зелье здоровья.");
            break;
        case 4:
            hero.AddPotion(PotionType::eStoneSkin);
            m_ui.Log(EventCategory::eHealing, "Монстр оставил зелье каменной кожи.");
            break;
        default:
            hero.AddPotion(PotionType::eStrength);
            m_ui.Log(EventCategory::eHealing, "Монстр оставил зелье силы.");
            break;
        }
    }
    return true;
}

bool Game::SpendSkillPoint(Character& hero)
{
    std::vector<SkillUpgrade> availableUpgrades;
    constexpr std::array<SkillUpgrade, 7> UPGRADES{
        SkillUpgrade::eHealth,
        SkillUpgrade::eDamage,
        SkillUpgrade::eBasicAccuracy,
        SkillUpgrade::eStrongAccuracy,
        SkillUpgrade::eSuperCharge,
        SkillUpgrade::eEvasion,
        SkillUpgrade::eDefense
    };
    std::cout << "\nВыберите улучшение:\n";
    for (const SkillUpgrade upgrade : UPGRADES)
    {
        if (!hero.CanApplyUpgrade(upgrade))
        {
            continue;
        }

        availableUpgrades.push_back(upgrade);
        std::string detail;
        switch (upgrade)
        {
        case SkillUpgrade::eHealth:
            detail = " (+" + std::to_string(HEALTH_UPGRADE_AMOUNT)
                + " к максимуму и текущему HP)";
            break;
        case SkillUpgrade::eDamage:
            detail = " (+" + std::to_string(DAMAGE_UPGRADE_AMOUNT)
                + " к базовому урону)";
            break;
        case SkillUpgrade::eBasicAccuracy:
        case SkillUpgrade::eStrongAccuracy:
            detail = " (+" + std::to_string(ACCURACY_UPGRADE_AMOUNT)
                + "% к шансу попадания)";
            break;
        case SkillUpgrade::eSuperCharge:
            detail = " (заряд за "
                + std::to_string(hero.GetSuperAttackKillsRequired() - 1)
                + " убийства)";
            break;
        case SkillUpgrade::eEvasion:
            detail = " (+";
            detail += std::to_string(EVASION_UPGRADE_AMOUNT);
            detail += "% к шансу уклонения)";
            break;
        case SkillUpgrade::eDefense:
            detail = " (-";
            detail += std::to_string(DEFENSE_UPGRADE_AMOUNT);
            detail += " к урону врагов)";
            break;
        }
        std::cout << availableUpgrades.size() << ". "
                  << Character::GetUpgradeName(upgrade) << detail << "\n";
    }

    if (availableUpgrades.empty())
    {
        m_ui.Log(
            EventCategory::eInfo,
            "Все улучшения уже изучены. Очко навыков сохранено.");
        return true;
    }

    const auto choice = ReadInteger(
        "Улучшение: ",
        1,
        static_cast<int>(availableUpgrades.size()));
    if (!choice.has_value())
    {
        return false;
    }

    const SkillUpgrade upgrade =
        availableUpgrades[static_cast<std::size_t>(*choice - 1)];
    if (!hero.ApplyUpgrade(upgrade))
    {
        m_ui.Log(EventCategory::eError, "Не удалось применить улучшение.");
        return false;
    }

    m_ui.Log(
        EventCategory::eSuccess,
        "Улучшение: " + std::string{ Character::GetUpgradeName(upgrade) } + ".");
    return true;
}

bool Game::OpenShop(Character& hero)
{
    std::cout << "\nМАГАЗИН ПОДЗЕМЕЛЬЯ\n"
              << "Монеты: " << hero.GetCoins() << "\n"
              << "1. Малое зелье здоровья — " << SMALL_POTION_PRICE
              << " монет (восстанавливает 30 HP)\n"
              << "2. Среднее зелье здоровья — " << MEDIUM_POTION_PRICE
              << " монет (восстанавливает 55 HP)\n"
              << "3. Большое зелье здоровья — " << LARGE_POTION_PRICE
              << " монет (восстанавливает 85 HP)\n"
              << "4. Зелье каменной кожи — " << STONE_SKIN_POTION_PRICE
              << " монет (урон -4 на 3 хода)\n"
              << "5. Зелье силы — " << STRENGTH_POTION_PRICE
              << " монет (урон +5 на 3 хода)\n"
              << "0. Выйти\n";
    const auto choice = ReadInteger("Покупка: ", 0, 5);
    if (!choice.has_value() || *choice == 0)
    {
        return true;
    }

    PotionType type;
    int price;
    switch (*choice)
    {
    case 1:
        type = PotionType::eSmallHealth;
        price = SMALL_POTION_PRICE;
        break;
    case 2:
        type = PotionType::eMediumHealth;
        price = MEDIUM_POTION_PRICE;
        break;
    case 3:
        type = PotionType::eLargeHealth;
        price = LARGE_POTION_PRICE;
        break;
    case 4:
        type = PotionType::eStoneSkin;
        price = STONE_SKIN_POTION_PRICE;
        break;
    default:
        type = PotionType::eStrength;
        price = STRENGTH_POTION_PRICE;
        break;
    }

    if (hero.GetCoins() < price)
    {
        m_ui.Log(EventCategory::eError, "Недостаточно монет.");
        return true;
    }

    if (!hero.SpendCoins(price))
    {
        m_ui.Log(EventCategory::eError, "Недостаточно монет.");
        return true;
    }
    hero.AddPotion(type);
    m_ui.Log(
        EventCategory::eHealing,
        "Покупка совершена. Осталось монет: "
            + std::to_string(hero.GetCoins()) + ".");
    return true;
}

void Game::DrinkPotion(Character& hero)
{
    std::cout << "\nИнвентарь зелий:\n"
              << "1. Малое зелье здоровья ("
              << hero.GetPotionCount(PotionType::eSmallHealth) << ")\n"
              << "2. Среднее зелье здоровья ("
              << hero.GetPotionCount(PotionType::eMediumHealth) << ")\n"
              << "3. Большое зелье здоровья ("
              << hero.GetPotionCount(PotionType::eLargeHealth) << ")\n"
              << "4. Зелье каменной кожи ("
              << hero.GetPotionCount(PotionType::eStoneSkin) << ")\n"
              << "5. Зелье силы ("
              << hero.GetPotionCount(PotionType::eStrength) << ")\n"
              << "0. Назад\n";
    const auto choice = ReadInteger("Зелье: ", 0, 5);
    if (!choice.has_value() || *choice == 0)
    {
        return;
    }

    PotionType type;
    switch (*choice)
    {
    case 1: type = PotionType::eSmallHealth; break;
    case 2: type = PotionType::eMediumHealth; break;
    case 3: type = PotionType::eLargeHealth; break;
    case 4: type = PotionType::eStoneSkin; break;
    default: type = PotionType::eStrength; break;
    }

    if (hero.GetPotionCount(type) == 0)
    {
        m_ui.Log(EventCategory::eError, "Такого зелья нет в инвентаре.");
        return;
    }

    if (type == PotionType::eSmallHealth
        || type == PotionType::eMediumHealth
        || type == PotionType::eLargeHealth)
    {
        if (hero.GetHealth() >= hero.GetMaxHealth())
        {
            m_ui.Log(EventCategory::eWarning, "Здоровье максимальное. Зелье не потрачено.");
            return;
        }
        const int oldHealth = hero.GetHealth();
        if (!hero.UsePotion(type))
        {
            m_ui.Log(EventCategory::eError, "Не удалось использовать зелье.");
            return;
        }
        m_ui.Log(
            EventCategory::eHealing,
            "Зелье восстановило " + std::to_string(hero.GetHealth() - oldHealth) + " HP.");
        return;
    }

    if (!hero.UsePotion(type))
    {
        m_ui.Log(EventCategory::eError, "Не удалось использовать зелье.");
        return;
    }
    if (type == PotionType::eStoneSkin)
    {
        m_ui.Log(
            EventCategory::eHealing,
            "Каменная кожа активирована на 3 хода.");
    }
    else
    {
        m_ui.Log(
            EventCategory::eWarning,
            "Зелье силы активировано на 3 хода.");
    }
}

bool Game::Move(Character& hero, Dungeon& dungeon)
{
    const Room& currentRoom = dungeon.GetCurrentRoom();
    if (!currentRoom.IsInspected())
    {
        m_ui.Log(EventCategory::eWarning, "Сначала осмотритесь в комнате.");
        return true;
    }
    if (currentRoom.HasLiveMonster())
    {
        m_ui.Log(EventCategory::eWarning, "Нельзя уйти, пока в комнате жив монстр.");
        return true;
    }

    const std::vector<Exit> exits = currentRoom.GetExits();
    if (exits.empty())
    {
        m_ui.Log(EventCategory::eWarning, "Выходов из комнаты нет.");
        return true;
    }

    std::vector<std::string> actions{ "ДОСТУПНЫЕ ПРОХОДЫ" };
    for (std::size_t index = 0; index < exits.size(); ++index)
    {
        std::string action = std::to_string(index + 1) + ". "
            + std::string{ DirectionName(exits[index].direction) }
            + " (комната " + std::to_string(exits[index].roomId + 1) + ")";
        if (exits[index].roomId == dungeon.GetBossRoomId())
        {
            action += " — финальная комната, босс";
        }
        actions.push_back(std::move(action));
    }
    actions.push_back("0. Остаться");

    m_ui.RenderGame(hero, dungeon, actions, "Номер прохода: ");
    const auto exitChoice = ReadInteger("", 0, static_cast<int>(exits.size()));
    if (!exitChoice.has_value())
    {
        return false;
    }
    if (*exitChoice == 0)
    {
        return true;
    }

    const Exit& exit = exits[static_cast<std::size_t>(*exitChoice - 1)];
    if (exit.roomId == dungeon.GetBossRoomId())
    {
        const std::vector<std::string> confirmationActions{
            "1. Да, я готов",
            "2. Нет, продолжить исследование"
        };
        m_ui.Log(EventCategory::eWarning, "За проходом находится финальный босс.");
        m_ui.RenderGame(
            hero,
            dungeon,
            confirmationActions,
            "Войти к боссу? ",
            nullptr);
        const auto confirmation = ReadInteger("", 1, 2);
        if (!confirmation.has_value())
        {
            return false;
        }
        if (*confirmation == 2)
        {
            return true;
        }
    }

    if (!dungeon.Move(exit.direction))
    {
        m_ui.Log(EventCategory::eError, "Сейчас нельзя пройти в этом направлении.");
        return true;
    }

    const Room& nextRoom = dungeon.GetCurrentRoom();
    m_ui.Log(
        EventCategory::eRoom,
        "Переход в комнату " + std::to_string(nextRoom.GetId() + 1) + ".");
    return true;
}

}
