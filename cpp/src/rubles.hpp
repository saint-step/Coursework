#pragma once

#include <compare>
#include <iomanip>
#include <ios>
#include <ostream>

namespace dnd
{

inline constexpr long long KOPECKS_PER_RUBLE{ 100 };
inline constexpr int KOPECKS_WIDTH{ 2 };

class Rubles
{
private:
    long long m_kopecks{ 0 };

public:
    Rubles() = default;

    explicit Rubles(long long rubles, int kopecks = 0)
        : m_kopecks{ rubles * KOPECKS_PER_RUBLE + kopecks }
    {
    }

    Rubles& operator+=(Rubles other)
    {
        m_kopecks += other.m_kopecks;
        return *this;
    }

    Rubles& operator*=(int count)
    {
        m_kopecks *= count;
        return *this;
    }

    friend Rubles operator+(Rubles left, Rubles right)
    {
        left += right;
        return left;
    }

    friend Rubles operator*(Rubles price, int count)
    {
        price *= count;
        return price;
    }

    friend Rubles operator*(int count, Rubles price)
    {
        return price * count;
    }

    auto operator<=>(const Rubles&) const = default;

    friend std::ostream& operator<<(std::ostream& out, Rubles money)
    {
        const long long kopecks = money.m_kopecks % KOPECKS_PER_RUBLE;
        return out << money.m_kopecks / KOPECKS_PER_RUBLE << ','
                   << std::setw(KOPECKS_WIDTH) << std::setfill('0')
                   << (kopecks < 0 ? -kopecks : kopecks)
                   << std::setfill(' ') << " руб.";
    }
};

}
