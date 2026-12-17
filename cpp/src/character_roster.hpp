#pragma once

#include "character.hpp"

#include <array>
#include <concepts>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

namespace dnd
{

template <typename T>
    requires std::derived_from<T, ICharacterAction>
class CharacterRoster
{
private:
    static constexpr std::size_t CAPACITY{ 5 };
    std::array<std::unique_ptr<T>, CAPACITY> m_characters{};
    std::size_t m_count{ 0 };

public:
    template <typename U>
        requires std::derived_from<U, T>
    void Add(std::unique_ptr<U> character)
    {
        if (m_count == CAPACITY)
        {
            throw std::length_error{ "Список персонажей заполнен" };
        }
        m_characters[m_count++] = std::move(character);
    }

    [[nodiscard]] std::size_t Size() const
    {
        return m_count;
    }

    void UseAll() const
    {
        for (std::size_t i = 0; i < m_count; ++i)
        {
            m_characters[i]->UseSpecialAction();
        }
    }
};

}
