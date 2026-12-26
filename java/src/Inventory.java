import java.util.EnumMap;
import java.util.Map;

final class Inventory
{
    private final Map<PotionType, Integer> items = new EnumMap<>(PotionType.class);

    int count()
    {
        return items.values().stream().mapToInt(Integer::intValue).sum();
    }

    int count(PotionType potion)
    {
        return items.getOrDefault(potion, 0);
    }

    void add(PotionType potion)
    {
        items.merge(potion, 1, Integer::sum);
    }

    boolean consume(PotionType potion)
    {
        Integer count = items.get(potion);
        if (count == null)
        {
            return false;
        }
        if (count == 1)
        {
            items.remove(potion);
        }
        else
        {
            items.put(potion, count - 1);
        }
        return true;
    }
}
