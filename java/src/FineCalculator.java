import java.util.Objects;
import java.util.function.Function;

public final class FineCalculator {
    private Function<Integer, Rubles> policy;

    public FineCalculator(Function<Integer, Rubles> policy) {
        this.policy = Objects.requireNonNull(policy, "Политика штрафа не задана");
    }

    public void setPolicy(Function<Integer, Rubles> policy) {
        this.policy = Objects.requireNonNull(policy, "Политика штрафа не задана");
    }

    public Rubles fineFor(int overdueDays) {
        return policy.apply(overdueDays);
    }
}
