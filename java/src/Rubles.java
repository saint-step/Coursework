public final class Rubles implements Comparable<Rubles> {
    private final long kopecks;

    public Rubles() {
        this(0);
    }

    public Rubles(long rubles) {
        this(rubles, 0);
    }

    public Rubles(long rubles, int extraKopecks) {
        this.kopecks = rubles * 100 + extraKopecks;
    }

    public Rubles plus(Rubles other) {
        long sum = kopecks + other.kopecks;
        return new Rubles(sum / 100, (int) (sum % 100));
    }

    public Rubles times(int count) {
        long product = kopecks * count;
        return new Rubles(product / 100, (int) (product % 100));
    }

    long getKopecksForPackage() {
        return kopecks;
    }

    @Override
    public int compareTo(Rubles other) {
        return Long.compare(kopecks, other.kopecks);
    }

    @Override
    public boolean equals(Object other) {
        if (this == other) {
            return true;
        }
        if (!(other instanceof Rubles)) {
            return false;
        }
        Rubles rubles = (Rubles) other;
        return kopecks == rubles.kopecks;
    }

    @Override
    public int hashCode() {
        return Long.hashCode(kopecks);
    }

    @Override
    public String toString() {
        return RublesPrinter.format(this);
    }
}
