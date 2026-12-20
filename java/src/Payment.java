public sealed interface Payment permits Payment.Cash, Payment.Card, Payment.Waiver {
    record Cash(Rubles amount) implements Payment {
    }

    record Card(Rubles amount, String lastDigits) implements Payment {
    }

    record Waiver(String reason) implements Payment {
    }
}
