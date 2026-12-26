public class NormalAttackBehavior implements AttackBehavior {
    @Override
    public int calculateDamage(int attackPower, int weaponDamage) {
        return attackPower + weaponDamage;
    }

    @Override
    public String getName() {
        return "Обычная атака";
    }
}
