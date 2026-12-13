public class StrongAttackBehavior implements AttackBehavior {
    @Override
    public int calculateDamage(int attackPower, int weaponDamage) {
        return (attackPower + weaponDamage) * 2;
    }

    @Override
    public String getName() {
        return "Сильная атака";
    }
}
