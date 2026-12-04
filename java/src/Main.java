public class Main {
    public static void main(String[] args) {
        Warrior stepan = new Warrior("Сир Степан", 100, 15);
        stepan.pickUpItem(new Item("Стальной меч", Item.Type.WEAPON, 15, 0));

        System.out.println("Поверхностная копия");
        Warrior poverhnostCopy = new Warrior(stepan);
        poverhnostCopy.pickUpItem(new Item("Зелье", Item.Type.POTION, 0, 20));
        System.out.println("Предметов у героя: " + stepan.getInventorySize());
        System.out.println("Предметов у копии: " + poverhnostCopy.getInventorySize());

        System.out.println("\nГлубокая копия");
        Warrior deepCopy = stepan.deepCopy();
        deepCopy.pickUpItem(new Item("Свиток", Item.Type.POTION, 0, 5));
        System.out.println("Предметов у героя: " + stepan.getInventorySize());
        System.out.println("Предметов у глубокой копии: " + deepCopy.getInventorySize());

        System.out.println("\nПереопределение метода");
        System.out.println(stepan.describe());
        Mage mag = new Mage("Гендальф", 75, 25);
        System.out.println(mag.describe());

        System.out.println("\nСравнение предметов");
        Item first = new Item("Зелье", Item.Type.POTION, 0, 20);
        Item second = new Item("Зелье", Item.Type.POTION, 0, 20);
        System.out.println("Предметы равны: " + first.equals(second));
        System.out.println("Хэш-коды равны: " + (first.hashCode() == second.hashCode()));
        System.out.println("Создано предметов: " + Item.getCreatedCount());
    }
}
