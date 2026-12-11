import java.util.Objects;

public class CombatSystem {
    private AttackBehavior behavior;

    public CombatSystem(AttackBehavior behavior) {
        this.behavior = Objects.requireNonNull(behavior, "Не задано поведение атаки");
    }

    public void setBehavior(AttackBehavior behavior) {
        this.behavior = Objects.requireNonNull(behavior, "Не задано поведение атаки");
    }

    public void attack(BaseCharacter character, Item weapon) {
        if (weapon.getType() != Item.Type.WEAPON) {
            throw new GameRuleException(weapon.getName() + " не является оружием");
        }

        int damage = behavior.calculateDamage(character.getAttackPower(), weapon.getDamage());
        System.out.println(behavior.getName() + ": " + character.getName()
                + " наносит " + damage + " урона");
    }
}
