import java.util.Objects;

public class Item implements Comparable<Item> {
    private static int createdCount = 0;

    public enum Type {
        WEAPON,
        POTION
    }

    private final String name;
    private final Type type;
    private final int damage;
    private final int heal;

    public Item(String name, Type type, int damage, int heal) {
        this.name = name;
        this.type = type;
        this.damage = damage;
        this.heal = heal;
        createdCount++;
    }

    public Item(Item other) {
        this(other.name, other.type, other.damage, other.heal);
    }

    public String getName() { return name; }
    public Type getType() { return type; }
    public int getDamage() { return damage; }
    public int getHeal() { return heal; }
    public static int getCreatedCount() { return createdCount; }

    @Override
    public int compareTo(Item other) {
        return name.compareTo(other.name);
    }

    public void print() {
        System.out.println("Предмет: " + name + " (Урон: " + damage + ", Лечение: " + heal + ")");
    }

    @Override
    public String toString() {
        return "Предмет: " + name + " (Урон: " + damage + ", Лечение: " + heal + ")";
    }

    @Override
    public boolean equals(Object other) {
        if (this == other) {
            return true;
        }
        if (other == null || getClass() != other.getClass()) {
            return false;
        }
        Item item = (Item) other;
        return damage == item.damage
                && heal == item.heal
                && Objects.equals(name, item.name)
                && type == item.type;
    }

    @Override
    public int hashCode() {
        return Objects.hash(name, type, damage, heal);
    }
}
