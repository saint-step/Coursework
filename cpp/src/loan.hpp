#pragma once

#include "rubles.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

namespace dnd
{

struct Loan
{
    std::string borrower{};
    std::string itemName{};
    int overdueDays{ 0 };
    bool returned{ false };
};

enum class BorrowerCategory
{
    eAdventurer,
    eWarrior,
    eMage,
    eCount
};

inline constexpr int GRACE_DAYS{ 3 };
inline const std::array<Rubles, static_cast<std::size_t>(BorrowerCategory::eCount)> DAILY_FINES{
    Rubles{ 10 }, Rubles{ 5 }, Rubles{ 0 }
};

[[nodiscard]] inline Rubles DailyFine(BorrowerCategory category)
{
    return DAILY_FINES[static_cast<std::size_t>(category)];
}

class LoanRegistry
{
private:
    std::vector<Loan> m_loans;
    int m_graceDays;

public:
    LoanRegistry(std::vector<Loan> loans, int graceDays)
        : m_loans{ std::move(loans) }
        , m_graceDays{ graceDays }
    {
    }

    [[nodiscard]] auto CountDebtors() const
    {
        return std::ranges::count_if(m_loans, [this](const Loan& loan) {
            return !loan.returned && loan.overdueDays > m_graceDays;
        });
    }
};

}
