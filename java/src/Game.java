import java.util.ArrayList;
import java.util.List;
import java.util.Scanner;
import java.util.concurrent.ThreadLocalRandom;
import java.util.function.Supplier;

final class Game
{
    private static final List<Supplier<Hero>> CLASSES = List.of(
            Warrior::new, Mage::new, Rogue::new, Paladin::new,
            Ranger::new, Berserker::new, Cleric::new,
            Necromancer::new, Assassin::new, Druid::new);
    private static final SkillUpgrade[] UPGRADES = SkillUpgrade.values();
    private final Scanner input = new Scanner(System.in);
    private final ConsoleUI ui = new ConsoleUI();
    private Hero hero;
    private Dungeon dungeon;
    private boolean inputClosed;

    void run()
    {
        while (!inputClosed)
        {
            ui.renderMenu();
            Integer choice = readInteger("Выбор: ", 1, 2);
            if (choice == null || choice == 2)
            {
                return;
            }
            if (!startGame())
            {
                return;
            }
        }
    }

    private boolean startGame()
    {
        System.out.println("\nВыберите класс:");
        for (int i = 0; i < CLASSES.size(); i++)
        {
            Hero option = CLASSES.get(i).get();
            int range = option.damage();
            System.out.printf("%2d. %s — %s: %d HP, %d-%d урона%n",
                    i + 1, option.className(), option.description(),
                    option.maxHealth(), Math.max(1, range - 2), range + 2);
        }
        Integer classChoice = readInteger("Класс: ", 1, CLASSES.size());
        if (classChoice == null)
        {
            return false;
        }
        hero = CLASSES.get(classChoice - 1).get();

        System.out.println("\nВыберите сложность:");
        for (int i = 0; i < Difficulty.ALL.length; i++)
        {
            Difficulty difficulty = Difficulty.ALL[i];
            System.out.printf("%d. %s — %d комнат, шанс монстра %d%%, зелий %d%n",
                    i + 1, difficulty.name(), difficulty.roomCount(),
                    difficulty.monsterChance(), difficulty.startingPotions());
        }
        Integer difficultyChoice = readInteger("Сложность: ", 1, 3);
        if (difficultyChoice == null)
        {
            return false;
        }

        Difficulty difficulty = Difficulty.ALL[difficultyChoice - 1];
        hero.addStartingPotions(difficulty.startingPotions());
        dungeon = new Dungeon(difficulty);
        ui.clearEvents();
        ui.log("Выбран класс " + hero.className() + ". Сложность: "
                + difficulty.name() + ".");
        ui.log("Вход в подземелье. Стартовая комната безопасна.");
        return playDungeon();
    }

    private boolean playDungeon()
    {
        boolean victory = false;
        while (hero.alive() && !victory && !inputClosed)
        {
            List<String> actions = new ArrayList<>(List.of(
                    "1. Осмотреться",
                    "2. Выпить зелье",
                    "3. Перейти через проход"));
            if (dungeon.currentRoom().shop())
            {
                actions.add("4. Магазин");
            }
            ui.renderGame(hero, dungeon, actions, "Действие: ", null);
            Integer choice = readInteger("", 1, actions.size());
            if (choice == null)
            {
                return false;
            }
            switch (choice)
            {
                case 1 -> {
                    if (!inspectRoom())
                    {
                        return false;
                    }
                    victory = dungeon.currentRoom().bossRoom()
                            && !dungeon.currentRoom().hasLiveMonster();
                }
                case 2 -> drinkPotion();
                case 3 -> {
                    if (!move())
                    {
                        return false;
                    }
                }
                case 4 -> {
                    if (dungeon.currentRoom().shop())
                    {
                        shop();
                    }
                }
                default -> throw new IllegalStateException("Неизвестное действие");
            }
            if (dungeon.currentRoom().bossRoom()
                    && dungeon.currentRoom().monster() != null
                    && !dungeon.currentRoom().monster().alive())
            {
                victory = true;
            }
        }

        if (inputClosed)
        {
            return false;
        }
        boolean won = hero.alive() && victory;
        ui.log(won ? "Подземелье пройдено. Босс побеждён!"
                : "Герой пал. Игра окончена.");
        ui.renderResult(won);
        readLine("Нажмите Enter для выхода в главное меню.");
        return true;
    }

    private boolean inspectRoom()
    {
        Room room = dungeon.currentRoom();
        room.markInspected();
        ui.log("Осмотрена комната " + (room.id() + 1) + ".");
        if (room.bossDirection() != null)
        {
            ui.log("Проход " + directionName(room.bossDirection())
                    + " ведёт к финальному боссу.");
        }
        if (room.hasLiveMonster())
        {
            ui.log("На вас напал " + room.monster().name() + ".");
            return fight();
        }
        return true;
    }

    private boolean fight()
    {
        Room room = dungeon.currentRoom();
        Monster monster = room.monster();
        while (hero.alive() && monster.alive() && !inputClosed)
        {
            String superStatus = hero.superReady()
                    ? "ГОТОВ"
                    : "заряд " + hero.superKills() + "/" + hero.superKillsRequired();
            List<String> actions = List.of(
                    "1. " + hero.attackName(AttackType.BASIC) + " ("
                            + hero.hitChance(AttackType.BASIC) + "%)",
                    "2. " + hero.attackName(AttackType.STRONG) + " ("
                            + hero.hitChance(AttackType.STRONG) + "%, урон x1,5)",
                    "3. " + hero.attackName(AttackType.SUPER) + " (" + superStatus + ")",
                    "4. Выпить зелье");
            ui.renderGame(hero, dungeon, actions, "Действие в бою: ", monster);
            Integer choice = readInteger("", 1, 4);
            if (choice == null)
            {
                return false;
            }
            if (choice == 4)
            {
                drinkPotion();
                continue;
            }

            AttackType attack = AttackType.values()[choice - 1];
            if (attack == AttackType.SUPER && !hero.superReady())
            {
                ui.log("Суперудар ещё не заряжен.");
                continue;
            }
            if (attack == AttackType.SUPER && !hero.consumeSuper())
            {
                ui.log("Не удалось потратить заряд суперудара.");
                continue;
            }

            boolean hit = ThreadLocalRandom.current().nextInt(1, 101)
                    <= hero.hitChance(attack);
            if (hit)
            {
                int damage = monster.takeDamage(hero.rollDamage(attack));
                hero.advanceStrengthTurn();
                ui.log(hero.name() + " применяет «" + hero.attackName(attack)
                        + "» и наносит " + damage + " урона.");
            }
            else
            {
                ui.log(hero.name() + " промахивается: «"
                        + hero.attackName(attack) + "».");
            }

            if (!monster.alive())
            {
                ui.log(monster.name() + " повержен.");
                if (!room.bossRoom() && !rewardKill(monster))
                {
                    return false;
                }
                break;
            }

            if (hero.tryEvade())
            {
                ui.log(hero.name() + " увернулся от атаки " + monster.name() + ".");
            }
            else
            {
                int received = hero.receiveAttack(monster.rollDamage());
                if (received == 0)
                {
                    ui.log(monster.name() + " не нанёс урона.");
                }
                else
                {
                    ui.log(monster.name() + " наносит герою " + received + " урона.");
                }
            }
        }
        if (!hero.alive())
        {
            ui.log("Здоровье героя опустилось до нуля.");
        }
        if (room.bossRoom() && !monster.alive() && hero.alive())
        {
            ui.log("Финальный босс побеждён!");
        }
        return true;
    }

    private boolean rewardKill(Monster monster)
    {
        int experience = monster.experience();
        int levelsGained = hero.addExperience(experience);
        ui.log("Получено опыта: " + experience + ".");
        int coinAmount = (monster.coins() * (100 + hero.coinBonusPercent()) + 50) / 100;
        hero.addCoins(coinAmount);
        ui.log("Получено монет: " + coinAmount + ".");
        if (hero.registerKill())
        {
            ui.log("Суперудар заряжен!");
        }

        for (int level = 0; level < levelsGained; level++)
        {
            ui.log("Новый уровень: " + (hero.level() - levelsGained + level + 1)
                    + "! Получено очко навыков.");
            if (!spendSkillPoint())
            {
                return false;
            }
        }
        if (monster.dropsPotion())
        {
            PotionType potion = PotionType.values()[
                    ThreadLocalRandom.current().nextInt(PotionType.values().length)];
            hero.addPotion(potion);
            ui.log("Монстр оставил: " + potion.label + ".");
        }
        return true;
    }

    private boolean spendSkillPoint()
    {
        List<SkillUpgrade> available = new ArrayList<>();
        System.out.println("\nВыберите улучшение:");
        for (SkillUpgrade upgrade : UPGRADES)
        {
            if (!hero.canUpgrade(upgrade))
            {
                continue;
            }
            available.add(upgrade);
            System.out.printf("%d. %s — %s%n", available.size(),
                    Hero.upgradeName(upgrade), upgradeDetail(upgrade));
        }
        if (available.isEmpty())
        {
            ui.log("Все улучшения изучены. Очко навыков сохранено.");
            return true;
        }
        Integer choice = readInteger("Улучшение: ", 1, available.size());
        if (choice == null)
        {
            return false;
        }
        SkillUpgrade selected = available.get(choice - 1);
        if (!hero.upgrade(selected))
        {
            ui.log("Не удалось применить улучшение.");
            return false;
        }
        ui.log("Улучшение: " + Hero.upgradeName(selected) + ".");
        return true;
    }

    private String upgradeDetail(SkillUpgrade upgrade)
    {
        return switch (upgrade)
        {
            case HEALTH -> "+15 к максимуму и текущему HP";
            case DAMAGE -> "+3 к базовому урону";
            case BASIC_ACCURACY, STRONG_ACCURACY -> "+10% к шансу попадания";
            case SUPER_CHARGE -> "заряд за "
                    + (hero.superKillsRequired() - 1) + " убийства";
            case EVASION -> "+5% к шансу уклонения";
            case DEFENSE -> "-2 к урону врагов";
        };
    }

    private void shop()
    {
        System.out.println("\nМАГАЗИН ПОДЗЕМЕЛЬЯ");
        System.out.println("Монеты: " + hero.coins());
        PotionType[] stock = PotionType.values();
        for (int i = 0; i < stock.length; i++)
        {
            PotionType item = stock[i];
            String effect = item.isHealing()
                    ? "(восстанавливает " + item.healing + " HP)"
                    : item == PotionType.STONE_SKIN
                            ? "(урон -4 на 3 хода)"
                            : "(урон +5 на 3 хода)";
            System.out.printf("%d. %s — %d монет %s%n",
                    i + 1, item.label, item.price, effect);
        }
        System.out.println("0. Выйти");
        Integer choice = readInteger("Покупка: ", 0, stock.length);
        if (choice == null || choice == 0)
        {
            return;
        }
        PotionType item = stock[choice - 1];
        if (hero.coins() < item.price || !hero.spendCoins(item.price))
        {
            ui.log("Недостаточно монет.");
            return;
        }
        hero.addPotion(item);
        ui.log("Покупка совершена. Осталось монет: " + hero.coins() + ".");
    }

    private void drinkPotion()
    {
        System.out.println("\nИнвентарь зелий:");
        PotionType[] values = PotionType.values();
        for (int i = 0; i < values.length; i++)
        {
            System.out.printf("%d. %s (%d)%n",
                    i + 1, values[i].label, hero.potionCount(values[i]));
        }
        System.out.println("0. Назад");
        Integer choice = readInteger("Зелье: ", 0, values.length);
        if (choice == null || choice == 0)
        {
            return;
        }
        PotionType potion = values[choice - 1];
        if (hero.potionCount(potion) == 0)
        {
            ui.log("Такого зелья нет в инвентаре.");
            return;
        }
        if (potion.isHealing() && hero.health() >= hero.maxHealth())
        {
            ui.log("Здоровье максимальное. Зелье не потрачено.");
            return;
        }
        int oldHealth = hero.health();
        if (!hero.usePotion(potion))
        {
            ui.log("Не удалось использовать зелье.");
            return;
        }
        if (potion.isHealing())
        {
            ui.log("Зелье восстановило " + (hero.health() - oldHealth) + " HP.");
        }
        else if (potion == PotionType.STONE_SKIN)
        {
            ui.log("Каменная кожа активирована на 3 хода.");
        }
        else
        {
            ui.log("Зелье силы активировано на 3 хода.");
        }
    }

    private boolean move()
    {
        Room room = dungeon.currentRoom();
        if (!room.inspected())
        {
            ui.log("Сначала осмотритесь в комнате.");
            return true;
        }
        if (room.hasLiveMonster())
        {
            ui.log("Нельзя уйти, пока в комнате жив монстр.");
            return true;
        }
        List<Exit> exits = room.exits();
        if (exits.isEmpty())
        {
            ui.log("Выходов из комнаты нет.");
            return true;
        }
        System.out.println("\nДОСТУПНЫЕ ПРОХОДЫ");
        for (int i = 0; i < exits.size(); i++)
        {
            Exit exit = exits.get(i);
            String detail = exit.roomId() == dungeon.bossRoomId()
                    ? " — финальная комната, босс" : "";
            System.out.printf("%d. %s (комната %d)%s%n", i + 1,
                    directionName(exit.direction()), exit.roomId() + 1, detail);
        }
        System.out.println("0. Остаться");
        Integer choice = readInteger("Номер прохода: ", 0, exits.size());
        if (choice == null || choice == 0)
        {
            return choice != null;
        }
        Exit exit = exits.get(choice - 1);
        if (exit.roomId() == dungeon.bossRoomId())
        {
            System.out.println("За проходом находится финальный босс.");
            System.out.println("1. Да, я готов");
            System.out.println("2. Нет, продолжить исследование");
            Integer confirmation = readInteger("Войти к боссу? ", 1, 2);
            if (confirmation == null)
            {
                return false;
            }
            if (confirmation == 2)
            {
                return true;
            }
        }
        if (!dungeon.move(exit.direction()))
        {
            ui.log("Сейчас нельзя пройти в этом направлении.");
            return true;
        }
        ui.log("Переход в комнату " + (dungeon.currentRoom().id() + 1) + ".");
        return true;
    }

    private Integer readInteger(String prompt, int minimum, int maximum)
    {
        while (!inputClosed)
        {
            System.out.print(prompt);
            String line = readLine(null);
            if (line == null)
            {
                return null;
            }
            try
            {
                int value = Integer.parseInt(line.trim());
                if (value >= minimum && value <= maximum)
                {
                    return value;
                }
                System.out.printf("Введите число от %d до %d.%n", minimum, maximum);
            }
            catch (NumberFormatException exception)
            {
                System.out.println("Некорректный ввод. Введите целое число.");
            }
        }
        return null;
    }

    private String readLine(String prompt)
    {
        if (prompt != null)
        {
            System.out.print(prompt);
        }
        if (!input.hasNextLine())
        {
            inputClosed = true;
            return null;
        }
        return input.nextLine();
    }

    private static String directionName(Direction direction)
    {
        return switch (direction)
        {
            case NORTH -> "вверх";
            case EAST -> "направо";
            case SOUTH -> "вниз";
            case WEST -> "налево";
        };
    }
}
