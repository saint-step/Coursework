public final class ItemSearch {
    private ItemSearch() {
    }

    public static Item find(Item[] items, String name) {
        for (Item item : items) {
            if (item.getName().equals(name)) {
                return item;
            }
        }
        return null;
    }

    public static Item find(Item[] items, Item.Type type) {
        for (Item item : items) {
            if (item.getType() == type) {
                return item;
            }
        }
        return null;
    }
}
