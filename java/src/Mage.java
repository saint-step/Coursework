public final class Mage extends BaseCharacter implements SpecialAction {
    private final int magicPower;

    public Mage() {
        this("Безымянный", GameConstants.DEFAULT_HEALTH,
                GameConstants.DEFAULT_MAGIC);
    }

    public Mage(String name, int health, int magicPower) {
        super(name, health);
        this.magicPower = magicPower;
    }

    public Mage(Mage other) {
        super(other);
        this.magicPower = other.magicPower;
    }

    @Override
    public int getAttackPower() {
        return magicPower;
    }

    @Override
    public String describe() {
        return "Маг " + getName() + " | магическая сила: " + magicPower;
    }

    @Override
    public Mage deepCopy() {
        Mage copy = new Mage(this);
        copy.copyInventoryFrom(this);
        return copy;
    }

    @Override
    public void useSpecialAction() {
        System.out.println("Маг использует заклинание");
    }
}
