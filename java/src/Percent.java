public final class Percent {
    private Percent() {
    }

    public static <T extends Number> double calculate(T part, T whole) {
        double total = whole.doubleValue();
        if (total == 0.0) {
            throw new IllegalArgumentException("Percent: whole не может быть равен нулю");
        }
        return 100.0 * part.doubleValue() / total;
    }
}
