import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.Comparator;
import java.util.LinkedList;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;
import java.util.function.Predicate;

public class Main {
    private static final int LATE_DAYS = 10;
    private static final int MONTH_DAYS = 30;
    private static final int GRACE_DAYS = 3;
    private static final int DAILY_FINE = 10;
    private static final int STUDENT_FINE = 5;
    private static final int MAX_STUDENT_FINE = 100;

    private static Rubles total(List<Rubles> amounts) {
        return amounts.stream().reduce(new Rubles(), Rubles::plus);
    }

    private static Rubles dailyFine(Rubles[] rates, BorrowerCategory category) {
        return rates[category.ordinal()];
    }

    private static String describePayment(Payment payment) {
        return switch (payment) {
            case Payment.Cash cash -> "Наличными: " + cash.amount();
            case Payment.Card card -> "Картой *" + card.lastDigits() + ": " + card.amount();
            case Payment.Waiver waiver -> "Списано: " + waiver.reason();
        };
    }

    private static <T> void printAll(Iterable<T> values) {
        values.forEach(value -> System.out.print(value + "; "));
        System.out.println();
    }

    public static void main(String[] args) {
        System.out.println("Персонажи в ArrayList через общий тип:");
        List<BaseCharacter> characters = new ArrayList<>();
        characters.add(new Warrior("Воин", GameConstants.DEFAULT_HEALTH,
                GameConstants.DEFAULT_STRENGTH));
        characters.add(new Mage("Маг", GameConstants.DEFAULT_HEALTH,
                GameConstants.DEFAULT_MAGIC));
        characters.forEach(character -> System.out.println(character.describe()));

        System.out.println("\nМассив тарифов и List.subList:");
        Rubles[] dailyFines = { new Rubles(10), new Rubles(5), new Rubles(0) };
        List<Rubles> rates = Arrays.asList(dailyFines);
        System.out.println("Первые два тарифа: " + total(rates.subList(0, 2)));

        LinkedList<String> waitlist = new LinkedList<>(
                List.of("Сир Степан", "Воин", "Гендальф"));
        TreeMap<String, Rubles> debts = new TreeMap<>();
        debts.put("Воин", new Rubles(30));
        debts.put("Сир Степан", new Rubles(120));
        debts.merge("Гендальф", new Rubles(15), Rubles::plus);
        System.out.println("Долги:");
        debts.forEach((borrower, debt) -> System.out.println(borrower + ": " + debt));

        List<Loan> loans = new ArrayList<>(List.of(
                new Loan("Сир Степан", "Стальной меч", 0, true),
                new Loan("Воин", "Щит", 12, false),
                new Loan("Гендальф", "Посох", 40, false),
                new Loan("Воин", "Зелье лечения", 2, false)));

        System.out.println("\nПоиск и сортировка:");
        System.out.println("Воин в очереди: " + waitlist.contains("Воин")
                + ", позиция: " + waitlist.indexOf("Воин"));
        loans.stream()
                .filter(loan -> loan.itemName().startsWith("Пос"))
                .findFirst()
                .ifPresent(loan -> System.out.println(
                        "Найдена выдача: " + loan.borrower() + " — " + loan.itemName()));

        Comparator<Loan> byOverdue = Comparator.comparingInt(Loan::overdueDays);
        System.out.println("Минимальная просрочка: "
                + Collections.min(loans, byOverdue).overdueDays());
        System.out.println("Максимальная просрочка: "
                + Collections.max(loans, byOverdue).overdueDays());

        loans.sort(Comparator.comparing(Loan::itemName));
        List<Loan> archive = new ArrayList<>(loans);
        List<Loan> overdue = loans.stream()
                .filter(loan -> loan.overdueDays() > 0 && !loan.returned())
                .toList();
        System.out.println("Архив: " + archive.size() + ", просрочено: " + overdue.size());

        LoanRegistry registry = new LoanRegistry(loans, GRACE_DAYS);
        System.out.println("Должников после льготного срока: " + registry.countDebtors());
        System.out.println("Свыше месяца: "
                + loans.stream().anyMatch(loan -> loan.overdueDays() > MONTH_DAYS));

        System.out.println("\nФильтрация и преобразование Stream API:");
        List<String> lateBorrowers = loans.stream()
                .filter(loan -> loan.overdueDays() > LATE_DAYS)
                .map(Loan::borrower)
                .toList();
        printAll(lateBorrowers);

        List<Rubles> fines = loans.stream()
                .map(loan -> dailyFine(dailyFines, BorrowerCategory.ADVENTURER)
                        .times(loan.overdueDays()))
                .toList();
        System.out.println("Штрафы: " + total(fines));
        System.out.println("Тарифы: " + total(rates));

        System.out.println("\nЗахват в Java:");
        int limit = LATE_DAYS;
        Predicate<Loan> byValue = loan -> loan.overdueDays() > limit;
        // limit = MONTH_DAYS; // Не скомпилируется: значение используется в лямбде.
        System.out.println("Захваченный порог: "
                + loans.stream().filter(byValue).count());

        waitlist.remove("Воин");
        loans.removeIf(Loan::returned);
        System.out.println("После удаления: очередь " + waitlist.size()
                + ", выдачи " + loans.size());

        System.out.println("\nОплата через sealed interface:");
        List<Payment> payments = List.of(
                new Payment.Cash(new Rubles(120)),
                new Payment.Card(new Rubles(400), "4421"),
                new Payment.Waiver("участник гильдии"));
        payments.forEach(payment -> System.out.println(describePayment(payment)));

        System.out.println("\nСменяемое поведение FineCalculator:");
        FineCalculator calculator = new FineCalculator(
                days -> new Rubles(DAILY_FINE).times(days));
        System.out.println(calculator.fineFor(12));
        calculator.setPolicy(days -> {
            Rubles fine = new Rubles(STUDENT_FINE).times(days);
            Rubles limitFine = new Rubles(MAX_STUDENT_FINE);
            return fine.compareTo(limitFine) < 0 ? fine : limitFine;
        });
        System.out.println(calculator.fineFor(12));
        System.out.println(calculator.fineFor(40));

        System.out.println("Обобщённый метод — штрафы:");
        printAll(fines);
        System.out.println("Обобщённый метод — очередь:");
        printAll(waitlist);
    }
}
