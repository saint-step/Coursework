import java.util.ArrayList;
import java.util.List;

public class CharacterRoster<T extends SpecialAction> {
    private final List<T> characters = new ArrayList<>();

    public void add(T character) {
        characters.add(character);
    }

    public int size() {
        return characters.size();
    }

    public <U extends T> void addAll(List<U> otherCharacters) {
        characters.addAll(otherCharacters);
    }

    public void useAll() {
        for (T character : characters) {
            character.useSpecialAction();
        }
    }
}
