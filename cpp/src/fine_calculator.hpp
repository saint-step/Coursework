#pragma once

#include "rubles.hpp"

#include <functional>
#include <utility>

namespace dnd
{

class FineCalculator
{
private:
    std::function<Rubles(int)> m_policy;

public:
    explicit FineCalculator(std::function<Rubles(int)> policy)
        : m_policy{ std::move(policy) }
    {
    }

    void SetPolicy(std::function<Rubles(int)> policy)
    {
        m_policy = std::move(policy);
    }

    [[nodiscard]] Rubles FineFor(int overdueDays) const
    {
        return m_policy(overdueDays);
    }
};

}
