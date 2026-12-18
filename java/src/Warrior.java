public class Warrior extends BaseCharacter implements SpecialAction {
    private final int strength;

    public Warrior() {
        this("Безымянный", GameConstants.DEFAULT_HEALTH,
                GameConstants.DEFAULT_STRENGTH);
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

    public static String getKind() {
        return "Воин";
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

    @Override
    public void useSpecialAction() {
        System.out.println("Воин выполняет силовой удар");
    }
}
