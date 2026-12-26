public class StrongAttackBehavior implements AttackBehavior {
    @Override
    public int calculateDamage(int attackPower, int weaponDamage) {
        return (attackPower + weaponDamage) * GameConstants.STRONG_ATTACK_FACTOR;
    }

    @Override
    public String getName() {
        return "Сильная атака";
    }
}
