public abstract class BaseCharacter {
    private final String name;
    private int health;
    private final int maxHealth;
    private Inventory inventory;

    protected BaseCharacter(String name, int health) {
        this.name = name;
        this.health = health;
        this.maxHealth = health;
        this.inventory = new Inventory();
    }

    protected BaseCharacter(BaseCharacter other) {
        this.name = other.name;
        this.health = other.health;
        this.maxHealth = other.maxHealth;
        this.inventory = other.inventory;
    }

    public abstract int getAttackPower();

    public abstract BaseCharacter deepCopy();

    public static String getKind() {
        return "Персонаж";
    }

    public String describe() {
        return name + " | HP: " + health + "/" + maxHealth;
    }

    public void attack(Item weapon) {
        if (weapon.getType() != Item.Type.WEAPON) {
            throw new GameRuleException(weapon.getName() + " не является оружием");
        }
        System.out.println(name + " атакует с помощью " + weapon.getName()
                + " на " + (weapon.getDamage() + getAttackPower()) + " урона!");
    }

    public void heal(Item potion) {
        if (health >= maxHealth) {
            throw new GameRuleException("Здоровье уже максимальное");
        }
        if (potion.getType() != Item.Type.POTION) {
            throw new GameRuleException(potion.getName() + " не является зельем");
        }
        health += potion.getHeal();
        if (health > maxHealth) {
            health = maxHealth;
        }
        System.out.println(name + " выпил " + potion.getName()
                + ". Текущее HP: " + health);
    }

    public boolean pickUpItem(Item item) {
        return inventory.addItem(item);
    }

    public String getName() {
        return name;
    }

    public int getHealth() {
        return health;
    }

    public int getInventorySize() {
        return inventory.getSize();
    }

    public void printStatus() {
        System.out.println("Статус: " + describe());
        inventory.showItems();
    }

    protected void copyInventoryFrom(BaseCharacter other) {
        this.inventory = new Inventory(other.inventory);
    }
}
