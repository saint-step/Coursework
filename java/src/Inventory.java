public class Inventory {
    private final Item[] items; 
    private int count;         
    private final int capacity; 

    public Inventory() {
        this.capacity = GameConstants.INVENTORY_SIZE;
        this.items = new Item[capacity];
        this.count = 0;
    }

    public Inventory(Inventory other) {
        this.capacity = other.capacity;
        this.items = new Item[capacity];
        this.count = other.count;
        for (int i = 0; i < count; i++) {
            this.items[i] = new Item(other.items[i]);
        }
    }

    public boolean addItem(Item item) {
        if (count >= capacity) {
            throw new GameRuleException("Инвентарь заполнен");
        }
        items[count] = item; 
        count++;             
        return true;
    }

    public void showItems() {
        if (count == 0) {
            System.out.println("Инвентарь пуст.");
            return;
        }
        System.out.println("Содержимое:");
        for (int i = 0; i < count; i++) {
            items[i].print(); 
        }
    }

    public int getSize() {
        return count;
    }
}