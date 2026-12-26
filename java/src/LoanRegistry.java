import java.util.List;

public final class LoanRegistry {
    private final List<Loan> loans;
    private final int graceDays;

    public LoanRegistry(List<Loan> loans, int graceDays) {
        this.loans = List.copyOf(loans);
        this.graceDays = graceDays;
    }

    public long countDebtors() {
        return loans.stream()
                .filter(loan -> !loan.returned() && loan.overdueDays() > graceDays)
                .count();
    }
}
