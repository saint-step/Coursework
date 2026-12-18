#pragma once

#include <concepts>
#include <stdexcept>

namespace dnd
{

inline constexpr double PERCENT_BASE{ 100.0 };

template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template <Numeric T>
[[nodiscard]] double Percent(T part, T whole)
{
    if (whole == T{})
    {
        throw std::invalid_argument{ "Percent: whole не может быть равен нулю" };
    }
    return PERCENT_BASE * static_cast<double>(part) / static_cast<double>(whole);
}

}
