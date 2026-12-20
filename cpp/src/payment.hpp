#pragma once

#include "rubles.hpp"

#include <string>
#include <variant>

namespace dnd
{

struct Cash
{
    Rubles amount{};
};

struct Card
{
    Rubles amount{};
    std::string lastDigits{};
};

struct Waiver
{
    std::string reason{};
};

using Payment = std::variant<Cash, Card, Waiver>;

template <typename... Handlers>
struct Overloaded : Handlers...
{
    using Handlers::operator()...;
};

template <typename... Handlers>
Overloaded(Handlers...) -> Overloaded<Handlers...>;

}
