public class Warrior extends BaseCharacter {
    private final int strength;

    public Warrior() {
        this("Безымянный", 100, 15);
    }

    public Warrior(String name, int health, int strength) {
        super(name, health);
        this.strength = strength;
    }

    public Warrior(Warrior other) {
        super(other);
        this.strength = other.strength;
    }

    @Override
    public int getAttackPower() {
        return strength;
    }

    @Override
    public String describe() {
        return super.describe() + " | Воин, сила: " + strength;
    }

    @Override
    public Warrior deepCopy() {
        Warrior copy = new Warrior(this);
        copy.copyInventoryFrom(this);
        return copy;
    }
}
