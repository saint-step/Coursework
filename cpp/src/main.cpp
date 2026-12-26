#include <windows.h>

#include <algorithm>
#include <array>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <ranges>
#include <span>
#include <string>
#include <vector>

#include "character.hpp"
#include "fine_calculator.hpp"
#include "game_constants.hpp"
#include "loan.hpp"
#include "payment.hpp"
#include "rubles.hpp"

using namespace dnd;

namespace
{
constexpr int LATE_DAYS{ 10 };
constexpr int MONTH_DAYS{ 30 };
constexpr int ADULT_FINE{ 10 };
constexpr int STUDENT_FINE{ 5 };
constexpr int MAX_STUDENT_FINE{ 100 };

[[nodiscard]] Rubles Total(std::span<const Rubles> amounts)
{
    Rubles total{};
    std::ranges::for_each(amounts, [&total](Rubles amount) {
        total += amount;
    });
    return total;
}
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::cout << "Полиморфный вектор персонажей:\n";
    std::vector<std::unique_ptr<BaseCharacter>> characters;
    characters.push_back(std::make_unique<Warrior>("Воин", DEFAULT_HEALTH, DEFAULT_STRENGTH));
    characters.push_back(std::make_unique<Mage>("Маг", DEFAULT_HEALTH, DEFAULT_MAGIC));
    std::ranges::for_each(characters, [](const auto& character) {
        std::cout << *character << "\n";
    });

    std::cout << "\nМассив тарифов и span:\n";
    const std::span<const Rubles> firstFines{ DAILY_FINES };
    std::cout << "Первые два тарифа: " << Total(firstFines.first(2)) << "\n";

    std::list<std::string> waitlist{ "Сир Степан", "Воин", "Гендальф" };
    std::map<std::string, Rubles> debts{
        { "Воин", Rubles{ 30 } },
        { "Сир Степан", Rubles{ 120 } }
    };
    debts["Гендальф"] += Rubles{ 15 };
    std::cout << "Долги:\n";
    for (const auto& [borrower, debt] : debts)
    {
        std::cout << borrower << ": " << debt << "\n";
    }

    std::vector<Loan> loans{
        { "Сир Степан", "Стальной меч", 0, true },
        { "Воин", "Щит", 12, false },
        { "Гендальф", "Посох", 40, false },
        { "Воин", "Зелье лечения", 2, false }
    };

    std::cout << "\nПоиск и сортировка:\n";
    const auto waitingWarrior = std::ranges::find(waitlist, std::string{ "Воин" });
    std::cout << "Воин в очереди: " << (waitingWarrior != waitlist.end()) << "\n";
    const auto staffLoan = std::ranges::find_if(loans, [](const Loan& loan) {
        return loan.itemName.starts_with("Пос");
    });
    if (staffLoan != loans.end())
    {
        std::cout << "Найдена выдача: " << staffLoan->borrower << " — " << staffLoan->itemName << "\n";
    }

    const auto shortestLoan = std::ranges::min_element(loans, {}, &Loan::overdueDays);
    const auto longestLoan = std::ranges::max_element(loans, {}, &Loan::overdueDays);
    std::cout << "Минимальная просрочка: " << shortestLoan->overdueDays << "\n";
    std::cout << "Максимальная просрочка: " << longestLoan->overdueDays << "\n";

    const auto byItemName = [](const Loan& left, const Loan& right) {
        return left.itemName < right.itemName;
    };
    std::ranges::sort(loans, byItemName);

    std::vector<Loan> archive;
    std::ranges::copy(loans, std::back_inserter(archive));
    std::vector<Loan> overdue;
    std::ranges::copy_if(loans, std::back_inserter(overdue), [](const Loan& loan) {
        return loan.overdueDays > 0 && !loan.returned;
    });
    std::cout << "Архив: " << archive.size() << ", просрочено: " << overdue.size() << "\n";

    LoanRegistry registry{ loans, GRACE_DAYS };
    std::cout << "Должников после льготного срока: " << registry.CountDebtors() << "\n";

    std::cout << "Свыше месяца: "
              << std::ranges::any_of(loans, [](const Loan& loan) {
                     return loan.overdueDays > MONTH_DAYS;
                 })
              << "\n";

    std::cout << "\nЗахват по значению и ссылке:\n";
    int limit = LATE_DAYS;
    const auto byValue = [limit](const Loan& loan) {
        return loan.overdueDays > limit;
    };
    const auto byReference = [&limit](const Loan& loan) {
        return loan.overdueDays > limit;
    };
    limit = MONTH_DAYS;
    std::cout << "Копия порога: " << std::ranges::count_if(loans, byValue) << "\n";
    std::cout << "Ссылка на порог: " << std::ranges::count_if(loans, byReference) << "\n";

    {
        const auto isLate = [](const Loan& loan) {
            return loan.overdueDays > LATE_DAYS;
        };
        auto lateBorrowers = loans
            | std::views::filter(isLate)
            | std::views::transform([](const Loan& loan) {
                  return loan.borrower;
              });
        std::cout << "Должники (views): ";
        for (const auto& borrower : lateBorrowers)
        {
            std::cout << borrower << " ";
        }
        std::cout << "\n";
    }

    std::vector<Rubles> fines;
    std::ranges::transform(loans, std::back_inserter(fines), [](const Loan& loan) {
        return DailyFine(BorrowerCategory::eAdventurer) * loan.overdueDays;
    });
    std::cout << "Штрафы: " << Total(std::span<const Rubles>{ fines }) << "\n";
    std::cout << "Тарифы: " << Total(std::span<const Rubles>{ DAILY_FINES }) << "\n";

    std::erase(waitlist, std::string{ "Воин" });
    std::erase_if(loans, [](const Loan& loan) {
        return loan.returned;
    });
    std::cout << "После удаления: очередь " << waitlist.size()
              << ", выдачи " << loans.size() << "\n";

    std::cout << "\nОплата через variant:\n";
    const std::vector<Payment> payments{
        Cash{ Rubles{ 120 } },
        Card{ Rubles{ 400 }, "4421" },
        Waiver{ "участник гильдии" }
    };
    std::ranges::for_each(payments, [](const Payment& payment) {
        std::visit(Overloaded{
            [](const Cash& cash) {
                std::cout << "Наличными: " << cash.amount << "\n";
            },
            [](const Card& card) {
                std::cout << "Картой *" << card.lastDigits << ": " << card.amount << "\n";
            },
            [](const Waiver& waiver) {
                std::cout << "Списано: " << waiver.reason << "\n";
            }
        }, payment);
    });

    std::cout << "\nСменяемое поведение FineCalculator:\n";
    FineCalculator calculator{ [](int days) {
        return Rubles{ ADULT_FINE } * days;
    } };
    std::cout << calculator.FineFor(12) << "\n";
    calculator.SetPolicy([](int days) {
        return std::min(Rubles{ STUDENT_FINE } * days, Rubles{ MAX_STUDENT_FINE });
    });
    std::cout << calculator.FineFor(12) << "\n";
    std::cout << calculator.FineFor(40) << "\n";

    Rubles paid{};
    std::ranges::for_each(payments, [&paid](const Payment& payment) {
        std::visit([&paid](const auto& value) {
            if constexpr (requires { value.amount; })
            {
                paid += value.amount;
            }
        }, payment);
    });
    std::cout << "Оплачено: " << paid << "\n";

    const auto printAll = [](const auto& values) {
        std::ranges::for_each(values, [](const auto& value) {
            std::cout << value << "; ";
        });
        std::cout << "\n";
    };
    std::cout << "Обобщённая лямбда — суммы:\n";
    printAll(fines);
    std::cout << "Обобщённая лямбда — очередь:\n";
    printAll(waitlist);

    return 0;
}
