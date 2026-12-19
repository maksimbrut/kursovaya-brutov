#include "ingredient.hpp"

#include <iostream>

namespace kitchen
{

Ingredient::Ingredient(std::string_view name, double amount, std::string_view unit)
    : m_name{ name }
    , m_amount{ amount }
    , m_unit{ unit }
{
    std::cout << "[Ingredient] Создан: " << m_name << " (" << m_amount << " " << m_unit << ")\n";
}

Ingredient::Ingredient()
{
    std::cout << "[Ingredient] Создан по умолчанию: " << m_name << "\n";
}

Ingredient::~Ingredient()
{
    std::cout << "[Ingredient] Уничтожен: " << m_name << "\n";
}

void Ingredient::Add(double amount)
{
    if (amount <= 0.0)
    {
        std::cout << "[Ingredient] Ошибка: нельзя добавить неположительное количество\n";
        return;
    }
    m_amount += amount;
}

void Ingredient::Consume(double amount)
{
    if (amount <= 0.0 || amount > m_amount)
    {
        std::cout << "[Ingredient] Ошибка: недостаточно " << m_name
                  << " (нужно " << amount << ", есть " << m_amount << ")\n";
        return;
    }
    m_amount -= amount;
    std::cout << "[Ingredient] Израсходовано " << amount << " " << m_unit << " " << m_name << "\n";
}

} // namespace kitchen