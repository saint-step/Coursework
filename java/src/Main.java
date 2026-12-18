import java.util.Collections;

public class Main {
<<<<<<< Updated upstream
    public static void main(String[] args) {
        Item sword = new Item("Стальной меч", Item.Type.WEAPON, 15, 0);
        Item potion = new Item("Зелье лечения", Item.Type.POTION, 0, 20);
        Item[] items = { sword, potion };
=======
    private static final int HERO_HEALTH = 80;
    private static final int HERO_STRENGTH = 15;
    private static final int MAGE_HEALTH = 75;
    private static final int MAGE_MAGIC_POWER = 25;
    private static final int SWORD_DAMAGE = 15;
    private static final int POTION_HEAL = 20;

    private static void useSpecialAction(SpecialAction action) {
        action.useSpecialAction();
    }

    private static void tryUseSpecialAction(BaseCharacter character) {
        if (character instanceof SpecialAction) {
            useSpecialAction((SpecialAction) character);
        } else {
            System.out.println(character.getName() + " не умеет выполнять особое действие");
        }
    }

    private static void tryAttack(CombatSystem combat, BaseCharacter character, Item weapon) {
        try {
            combat.attack(character, weapon);
        } catch (GameRuleException error) {
            System.out.println("Нарушено правило: " + error.getMessage());
        } finally {
            System.out.println("Попытка атаки завершена");
        }
    }

    private static void tryHeal(BaseCharacter character, Item potion) {
        try {
            character.heal(potion);
        } catch (GameRuleException error) {
            System.out.println("Нарушено правило: " + error.getMessage());
        }
    }

    public static void main(String[] args) {
        Warrior hero = new Warrior("Сир Степан", HERO_HEALTH, HERO_STRENGTH);
        Mage mage = new Mage("Гендальф", MAGE_HEALTH, MAGE_MAGIC_POWER);
        Item sword = new Item("Стальной меч", Item.Type.WEAPON,
                SWORD_DAMAGE, GameConstants.NO_HEAL);
        Item potion = new Item("Зелье лечения", Item.Type.POTION,
                GameConstants.NO_DAMAGE, POTION_HEAL);
>>>>>>> Stashed changes

        System.out.println("Перегрузка поиска:");
        System.out.println("По названию: " + ItemSearch.find(items, "Стальной меч"));
        System.out.println("По типу: " + ItemSearch.find(items, Item.Type.POTION));

        System.out.println("\nЗначимый класс Rubles:");
        Rubles dailyFine = new Rubles(10);
        Rubles deposit = new Rubles(250, 50);
        Rubles total = dailyFine.times(12).plus(deposit).plus(new Rubles(0, 99));
        System.out.println("Итог: " + total);
        System.out.println("Меньше: " + (dailyFine.compareTo(deposit) < 0));
        System.out.println("Равны: " + dailyFine.equals(new Rubles(10, 0)));

        System.out.println("\nОбобщённый метод:");
        System.out.println(Percent.calculate(3, 12) + "%");
        System.out.println(Percent.calculate(1.5, 6.0) + "%");

        System.out.println("\nОбобщённый список персонажей:");
        CharacterRoster<Warrior> warriors = new CharacterRoster<>();
        warriors.addAll(Collections.singletonList(new Warrior("Воин", 100, 15)));
        System.out.println("Воинов: " + warriors.size());
        warriors.useAll();
        CharacterRoster<Mage> mages = new CharacterRoster<>();
        mages.add(new Mage("Маг", 80, 20));
        System.out.println("Магов: " + mages.size());
        mages.useAll();
    }
}
