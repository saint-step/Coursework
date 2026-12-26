#include "item.hpp"
#include <iostream>

namespace dnd {

    int Item::m_createdCount{0};

    Item::Item(std::string_view name, Type type, int damage, int heal)
        : m_name(name), m_type(type), m_damage(damage), m_heal(heal)
    {
        ++m_createdCount;
    }

    Item::Item() : m_name("Empty"), m_type(Type::eWeapon), m_damage(NO_DAMAGE), m_heal(NO_HEAL)
    {
    }

    std::string_view Item::GetName() const {return m_name;}
    int Item::GetDamage() const {return m_damage;}
    int Item::GetHeal() const {return m_heal;}
    Item::Type Item::GetType() const {return m_type;}
    int Item::GetCreatedCount() {return m_createdCount;}

    void Item::Print() const {
        std::cout << "Предмет: " << m_name << " (Урон: " << m_damage << ", Лечение: " << m_heal << ")\n";
    }
}