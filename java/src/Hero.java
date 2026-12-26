import java.util.concurrent.ThreadLocalRandom;

abstract class Hero
{
    private final String name;
    private int health;
    private int maxHealth;
    private int damageUpgrades;
    private int healthUpgrades;
    private int experience;
    private int nextLevelExperience = GameRules.XP_PER_LEVEL;
    private int level = 1;
    private int skillPoints;
    private int superKills;
    private int coins;
    private int evasionUpgrades;
    private int defenseUpgrades;
    private int stoneSkinTurns;
    private int strengthTurns;
    private boolean basicAccuracyUpgraded;
    private boolean strongAccuracyUpgraded;
    private boolean superChargeUpgraded;
    private final Inventory inventory = new Inventory();

    Hero(int maxHealth)
    {
        name = className();
        health = maxHealth;
        this.maxHealth = maxHealth;
    }

    abstract String className();
    abstract String description();
    abstract int baseDamage();
    abstract String attackName(AttackType attack);

    int damageReduction() { return defenseUpgrades * 2; }
    int potionHealingBonus() { return 0; }
    int basicAccuracyBonus() { return 0; }
    int strongAccuracyBonus() { return 0; }
    int coinBonusPercent() { return 0; }
    int evasionBonus() { return 0; }

    String name() { return name; }
    int health() { return health; }
    int maxHealth() { return maxHealth; }
    int level() { return level; }
    int experience() { return experience; }
    int nextLevelExperience() { return nextLevelExperience; }
    int skillPoints() { return skillPoints; }
    int coins() { return coins; }
    int potionCount() { return inventory.count(); }
    int potionCount(PotionType potion) { return inventory.count(potion); }
    int stoneSkinTurns() { return stoneSkinTurns; }
    int strengthTurns() { return strengthTurns; }
    boolean alive() { return health > 0; }
    boolean superReady() { return superKills >= superKillsRequired(); }
    int superKills() { return superKills; }
    int superKillsRequired() { return superChargeUpgraded ? 2 : 3; }
    int damage() { return baseDamage() + damageUpgrades * 3; }

    int evasionChance()
    {
        return Math.min(100, GameRules.BASE_EVASION + evasionBonus() + evasionUpgrades * 5);
    }

    int hitChance(AttackType attack)
    {
        return switch (attack)
        {
            case BASIC -> Math.min(100, 80 + basicAccuracyBonus()
                    + (basicAccuracyUpgraded ? 10 : 0));
            case STRONG -> Math.min(100, 60 + strongAccuracyBonus()
                    + (strongAccuracyUpgraded ? 10 : 0));
            case SUPER -> 100;
        };
    }

    int rollDamage(AttackType attack)
    {
        int rolled = ThreadLocalRandom.current().nextInt(
                Math.max(1, damage() - GameRules.DAMAGE_VARIANCE),
                damage() + GameRules.DAMAGE_VARIANCE + 1);
        int buff = strengthTurns > 0 ? 5 : 0;
        return switch (attack)
        {
            case BASIC -> rolled + buff;
            case STRONG -> (rolled * 150 + 50) / 100 + buff;
            case SUPER -> rolled * 250 / 100 + buff;
        };
    }

    boolean tryEvade()
    {
        return ThreadLocalRandom.current().nextInt(1, 101) <= evasionChance();
    }

    int takeDamage(int amount)
    {
        int actual = Math.min(health, Math.max(0, amount));
        health -= actual;
        return actual;
    }

    int heal(int amount)
    {
        int healed = Math.min(maxHealth - health, Math.max(0, amount));
        health += healed;
        return healed;
    }

    int addExperience(int amount)
    {
        experience += Math.max(0, amount);
        int gained = 0;
        while (experience >= nextLevelExperience)
        {
            experience -= nextLevelExperience;
            nextLevelExperience += GameRules.XP_LEVEL_STEP;
            level++;
            skillPoints++;
            gained++;
        }
        return gained;
    }

    boolean canUpgrade(SkillUpgrade upgrade)
    {
        if (skillPoints <= 0)
        {
            return false;
        }
        return switch (upgrade)
        {
            case HEALTH -> healthUpgrades < 3;
            case DAMAGE -> damageUpgrades < 3;
            case BASIC_ACCURACY -> !basicAccuracyUpgraded;
            case STRONG_ACCURACY -> !strongAccuracyUpgraded;
            case SUPER_CHARGE -> !superChargeUpgraded;
            case EVASION -> evasionUpgrades < 2;
            case DEFENSE -> defenseUpgrades < 2;
        };
    }

    boolean upgrade(SkillUpgrade upgrade)
    {
        if (!canUpgrade(upgrade))
        {
            return false;
        }
        switch (upgrade)
        {
            case HEALTH -> {
                healthUpgrades++;
                maxHealth += 15;
                health += 15;
            }
            case DAMAGE -> damageUpgrades++;
            case BASIC_ACCURACY -> basicAccuracyUpgraded = true;
            case STRONG_ACCURACY -> strongAccuracyUpgraded = true;
            case SUPER_CHARGE -> {
                superChargeUpgraded = true;
                superKills = Math.min(superKills, superKillsRequired());
            }
            case EVASION -> evasionUpgrades++;
            case DEFENSE -> defenseUpgrades++;
        }
        skillPoints--;
        return true;
    }

    static String upgradeName(SkillUpgrade upgrade)
    {
        return switch (upgrade)
        {
            case HEALTH -> "Здоровье";
            case DAMAGE -> "Урон";
            case BASIC_ACCURACY -> "Точность обычной атаки";
            case STRONG_ACCURACY -> "Точность сильной атаки";
            case SUPER_CHARGE -> "Заряд суперудара";
            case EVASION -> "Изворотливость";
            case DEFENSE -> "Защита";
        };
    }

    boolean registerKill()
    {
        if (superReady())
        {
            return false;
        }
        superKills = Math.min(superKills + 1, superKillsRequired());
        return superReady();
    }

    boolean consumeSuper()
    {
        if (!superReady())
        {
            return false;
        }
        superKills = 0;
        return true;
    }

    void addCoins(int amount) { coins += Math.max(0, amount); }

    boolean spendCoins(int amount)
    {
        if (amount < 0 || amount > coins)
        {
            return false;
        }
        coins -= amount;
        return true;
    }

    void addPotion(PotionType potion)
    {
        inventory.add(potion);
    }

    boolean usePotion(PotionType potion)
    {
        if (potionCount(potion) == 0)
        {
            return false;
        }
        if (potion.isHealing())
        {
            if (health >= maxHealth)
            {
                return false;
            }
            heal(potion.healing + potionHealingBonus());
        }
        else if (potion == PotionType.STONE_SKIN)
        {
            stoneSkinTurns = Math.max(stoneSkinTurns, GameRules.BUFF_TURNS);
        }
        else
        {
            strengthTurns = Math.max(strengthTurns, GameRules.BUFF_TURNS);
        }
        return inventory.consume(potion);
    }

    void advanceStrengthTurn() { strengthTurns = Math.max(0, strengthTurns - 1); }

    int receiveAttack(int damage)
    {
        int reduced = Math.max(0, damage - damageReduction());
        if (stoneSkinTurns > 0)
        {
            reduced = Math.max(0, reduced - 4);
            stoneSkinTurns--;
        }
        return takeDamage(reduced);
    }

    void addStartingPotions(int count)
    {
        for (int i = 0; i < count; i++)
        {
            addPotion(PotionType.SMALL_HEALTH);
        }
    }

    String status()
    {
        return name + " | HP " + health + "/" + maxHealth + " | Ур. " + level
                + " | Опыт " + experience + "/" + nextLevelExperience
                + " | Монеты " + coins + " | Зелий " + potionCount();
    }
}

final class Warrior extends Hero
{
    Warrior() { super(120); }
    String className() { return "Воин"; }
    String description() { return "Выносливый боец ближнего боя"; }
    int baseDamage() { return 8; }
    String attackName(AttackType a) { return switch (a) {
        case BASIC -> "Рубящий удар"; case STRONG -> "Сокрушительный удар";
        case SUPER -> "Удар титана";
    }; }
}

final class Mage extends Hero
{
    Mage() { super(100); }
    String className() { return "Маг"; }
    String description() { return "Дальний бой, уклонение +5%"; }
    int baseDamage() { return 10; }
    int evasionBonus() { return 5; }
    String attackName(AttackType a) { return switch (a) {
        case BASIC -> "Магическая стрела"; case STRONG -> "Огненный шар";
        case SUPER -> "Метеоритный дождь";
    }; }
}

final class Rogue extends Hero
{
    Rogue() { super(60); }
    String className() { return "Разбойник"; }
    String description() { return "Высокий урон, уклонение +10%"; }
    int baseDamage() { return 12; }
    int evasionBonus() { return 10; }
    String attackName(AttackType a) { return switch (a) {
        case BASIC -> "Быстрый выпад"; case STRONG -> "Коварный удар";
        case SUPER -> "Смертельный выпад";
    }; }
}

final class Paladin extends Hero
{
    Paladin() { super(140); }
    String className() { return "Паладин"; }
    String description() { return "Защитник, входящий урон -2"; }
    int baseDamage() { return 7; }
    int damageReduction() { return 2 + super.damageReduction(); }
    String attackName(AttackType a) { return switch (a) {
        case BASIC -> "Священный удар"; case STRONG -> "Щит праведника";
        case SUPER -> "Божественный суд";
    }; }
}

final class Ranger extends Hero
{
    Ranger() { super(75); }
    String className() { return "Следопыт"; }
    String description() { return "Меткий стрелок, обычная атака +10%"; }
    int baseDamage() { return 11; }
    int basicAccuracyBonus() { return 10; }
    int evasionBonus() { return 5; }
    String attackName(AttackType a) { return switch (a) {
        case BASIC -> "Меткий выстрел"; case STRONG -> "Град стрел";
        case SUPER -> "Выстрел охотника";
    }; }
}

final class Berserker extends Hero
{
    Berserker() { super(85); }
    String className() { return "Берсерк"; }
    String description() { return "При HP ниже половины урон +3"; }
    int baseDamage() { return 13 + (health() < maxHealth() / 2 ? 3 : 0); }
    String attackName(AttackType a) { return switch (a) {
        case BASIC -> "Бешеный рубеж"; case STRONG -> "Разрывной удар";
        case SUPER -> "Ярость предков";
    }; }
}

final class Cleric extends Hero
{
    Cleric() { super(110); }
    String className() { return "Клирик"; }
    String description() { return "Зелья лечат на 10 HP больше"; }
    int baseDamage() { return 9; }
    int potionHealingBonus() { return 10; }
    String attackName(AttackType a) { return switch (a) {
        case BASIC -> "Рассветный луч"; case STRONG -> "Кара небес";
        case SUPER -> "Священное сияние";
    }; }
}

final class Necromancer extends Hero
{
    Necromancer() { super(70); }
    String className() { return "Некромант"; }
    String description() { return "Монеты с врагов +5%, уклонение +5%"; }
    int baseDamage() { return 11; }
    int coinBonusPercent() { return 5; }
    int evasionBonus() { return 5; }
    String attackName(AttackType a) { return switch (a) {
        case BASIC -> "Костяной снаряд"; case STRONG -> "Мрак могил";
        case SUPER -> "Армия теней";
    }; }
}

final class Assassin extends Hero
{
    Assassin() { super(65); }
    String className() { return "Ассасин"; }
    String description() { return "Сильная атака +10%, уклонение +15%"; }
    int baseDamage() { return 14; }
    int strongAccuracyBonus() { return 10; }
    int evasionBonus() { return 15; }
    String attackName(AttackType a) { return switch (a) {
        case BASIC -> "Тихий клинок"; case STRONG -> "Удар в спину";
        case SUPER -> "Тень смерти";
    }; }
}

final class Druid extends Hero
{
    Druid() { super(115); }
    String className() { return "Друид"; }
    String description() { return "Монеты +2%, уклонение +5%"; }
    int baseDamage() { return 9; }
    int coinBonusPercent() { return 2; }
    int evasionBonus() { return 5; }
    String attackName(AttackType a) { return switch (a) {
        case BASIC -> "Шипы лозы"; case STRONG -> "Удар медведя";
        case SUPER -> "Гнев природы";
    }; }
}
