final class RublesPrinter {
    private RublesPrinter() {
    }

    static String format(Rubles rubles) {
        // Package access is shared with every class in the package, unlike C++ friend.
        long kopecks = rubles.getKopecksForPackage();
        return String.format("%d,%02d руб.", kopecks / 100, Math.abs(kopecks % 100));
    }
}
