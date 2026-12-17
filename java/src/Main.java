import java.util.Collections;

public class Main {
    public static void main(String[] args) {
        Item sword = new Item("Стальной меч", Item.Type.WEAPON, 15, 0);
        Item potion = new Item("Зелье лечения", Item.Type.POTION, 0, 20);
        Item[] items = { sword, potion };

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
