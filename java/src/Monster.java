import java.util.List;
import java.util.concurrent.ThreadLocalRandom;

abstract class Monster
{
    private int health;
    private final int attackDamage;
    private final int experience;
    private final int coins;
    private final boolean boss;

    Monster(int health, int damage, int experience, int coins, int statPercent)
    {
        this(health, damage, experience, coins, statPercent, false);
    }

    Monster(int health, int damage, int experience, int coins,
            int statPercent, boolean boss)
    {
        this.health = GameRules.scale(health, statPercent);
        attackDamage = GameRules.scale(damage, statPercent);
        this.experience = experience;
        this.coins = coins;
        this.boss = boss;
    }

    abstract String name();

    int health() { return health; }
    int attackDamage() { return attackDamage; }
    int experience() { return experience; }
    int coins() { return coins; }
    boolean boss() { return boss; }
    boolean alive() { return health > 0; }

    int takeDamage(int amount)
    {
        int actual = Math.min(health, Math.max(0, amount));
        health -= actual;
        return actual;
    }

    int rollDamage()
    {
        return ThreadLocalRandom.current().nextInt(
                Math.max(1, attackDamage - GameRules.DAMAGE_VARIANCE),
                attackDamage + GameRules.DAMAGE_VARIANCE + 1);
    }

    boolean dropsPotion()
    {
        return experience > 0
                && ThreadLocalRandom.current().nextInt(1, 101) <= GameRules.POTION_DROP_CHANCE;
    }

    static Monster random(int statPercent)
    {
        List<java.util.function.IntFunction<Monster>> types = List.of(
                Goblin::new, Slime::new, Wolf::new,
                Skeleton::new, Bandit::new, Wraith::new,
                Orc::new, Troll::new, Demon::new,
                GiantRat::new, Cultist::new, Dragon::new);
        return types.get(ThreadLocalRandom.current().nextInt(types.size()))
                .apply(statPercent);
    }
}

final class Goblin extends Monster
{
    Goblin(int percent) { super(30, 5, 20, 4, percent); }
    String name() { return "Гоблин"; }
}

final class Skeleton extends Monster
{
    Skeleton(int percent) { super(40, 6, 30, 7, percent); }
    String name() { return "Скелет"; }
}

final class Orc extends Monster
{
    Orc(int percent) { super(50, 7, 40, 10, percent); }
    String name() { return "Орк"; }
}

final class Slime extends Monster
{
    Slime(int percent) { super(24, 4, 18, 4, percent); }
    String name() { return "Слизень"; }
}

final class Wolf extends Monster
{
    Wolf(int percent) { super(28, 6, 22, 5, percent); }
    String name() { return "Волк"; }
}

final class Bandit extends Monster
{
    Bandit(int percent) { super(38, 7, 32, 8, percent); }
    String name() { return "Бандит"; }
}

final class Wraith extends Monster
{
    Wraith(int percent) { super(44, 8, 36, 9, percent); }
    String name() { return "Призрак"; }
}

final class Troll extends Monster
{
    Troll(int percent) { super(58, 9, 44, 11, percent); }
    String name() { return "Тролль"; }
}

final class Demon extends Monster
{
    Demon(int percent) { super(62, 11, 48, 13, percent); }
    String name() { return "Демон"; }
}

final class GiantRat extends Monster
{
    GiantRat(int percent) { super(26, 4, 16, 3, percent); }
    String name() { return "Крыса-мутант"; }
}

final class Cultist extends Monster
{
    Cultist(int percent) { super(42, 8, 34, 8, percent); }
    String name() { return "Культист"; }
}

final class Dragon extends Monster
{
    Dragon(int percent) { super(70, 12, 50, 15, percent); }
    String name() { return "Дракон"; }
}

final class MiniBoss extends Monster
{
    MiniBoss(int enemyPercent)
    {
        super(enemyPercent == 110 ? 110 : 130, 12, 70, 18, 100);
    }

    String name() { return "Мини-босс Страж глубин"; }
}

final class DungeonBoss extends Monster
{
    DungeonBoss(int enemyPercent)
    {
        super(enemyPercent == 110 ? 150 : enemyPercent == 130 ? 170 : 120,
                10, 0, 0, 100, true);
    }

    String name() { return "Босс Хранитель подземелья"; }
}
