import java.util.Arrays;

public class Main {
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
        Warrior hero = new Warrior("Сир Степан", 80, 15);
        Mage mage = new Mage("Гендальф", 75, 25);
        Item sword = new Item("Стальной меч", Item.Type.WEAPON, 15, 0);
        Item potion = new Item("Зелье лечения", Item.Type.POTION, 0, 20);

        System.out.println("Раннее связывание через static: " + BaseCharacter.getKind());
        System.out.println("Скрытый static-метод Warrior: " + Warrior.getKind());
        BaseCharacter baseHero = hero;
        System.out.println("Позднее связывание через BaseCharacter: " + baseHero.describe());

        System.out.println("\nРабота через интерфейс:");
        useSpecialAction(hero);
        useSpecialAction(mage);

        System.out.println("\nПроверка интерфейса через instanceof:");
        tryUseSpecialAction(baseHero);

        System.out.println("\nКонфигурирование атаки:");
        CombatSystem combat = new CombatSystem(new NormalAttackBehavior());
        tryAttack(combat, hero, sword);
        combat.setBehavior(new StrongAttackBehavior());
        tryAttack(combat, hero, sword);

        System.out.println("\nПроверка нарушения правила:");
        tryAttack(combat, hero, potion);
        tryHeal(hero, potion);

        System.out.println("\nСортировка предметов по названию:");
        Item[] items = { potion, sword };
        Arrays.sort(items);
        for (Item item : items) {
            System.out.println(item.getName());
        }
    }
}
