enum AttackType
{
    BASIC,
    STRONG,
    SUPER
}

enum SkillUpgrade
{
    HEALTH,
    DAMAGE,
    BASIC_ACCURACY,
    STRONG_ACCURACY,
    SUPER_CHARGE,
    EVASION,
    DEFENSE
}

enum PotionType
{
    SMALL_HEALTH("Малое зелье здоровья", 30, 30),
    MEDIUM_HEALTH("Среднее зелье здоровья", 55, 50),
    LARGE_HEALTH("Большое зелье здоровья", 85, 70),
    STONE_SKIN("Зелье каменной кожи", 0, 20),
    STRENGTH("Зелье силы", 0, 20);

    final String label;
    final int healing;
    final int price;

    PotionType(String label, int healing, int price)
    {
        this.label = label;
        this.healing = healing;
        this.price = price;
    }

    boolean isHealing()
    {
        return this == SMALL_HEALTH || this == MEDIUM_HEALTH || this == LARGE_HEALTH;
    }
}

record Difficulty(String name, int roomCount, int monsterChance,
        int startingPotions, int enemyPercent)
{
    static final Difficulty[] ALL = {
        new Difficulty("Нормальная", 20, 50, 3, 100),
        new Difficulty("Сложная", 30, 60, 5, 110),
        new Difficulty("Безумная", 35, 65, 7, 130)
    };
}

final class GameRules
{
    static final int GRID_WIDTH = 7;
    static final int GRID_HEIGHT = 5;
    static final int BASE_EVASION = 10;
    static final int EVASION_UPGRADE = 5;
    static final int DAMAGE_VARIANCE = 2;
    static final int POTION_DROP_CHANCE = 20;
    static final int BUFF_TURNS = 3;
    static final int XP_PER_LEVEL = 50;
    static final int XP_LEVEL_STEP = 15;

    private GameRules()
    {
    }

    static int scale(int value, int percent)
    {
        return Math.max(1, (value * percent + 50) / 100);
    }
}
