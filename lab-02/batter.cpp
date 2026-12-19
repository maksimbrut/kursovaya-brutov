#include "batter.hpp"

#include <iostream>

namespace kitchen
{

Batter::Batter(std::string_view name, double flourG, double milkMl, double eggsCount)
    : m_name{ name }
    , m_flour{ "Мука", flourG, "г" }
    , m_milk{ "Молоко", milkMl, "мл" }
    , m_eggs{ "Яйца", eggsCount, "шт" }
    , m_temperatureC{ 20.0 }
{
    std::cout << "[Batter] Создано тесто: " << m_name << "\n";
}

Batter::Batter()
{
    std::cout << "[Batter] Создано тесто по умолчанию: " << m_name << "\n";
}

Batter::~Batter()
{
    std::cout << "[Batter] Уничтожено тесто: " << m_name << "\n";
}

void Batter::Mix()
{
    std::cout << "[Batter] Перемешиваем тесто: " << m_name << "...\n";
}

void Batter::HeatTo(double tempC)
{
    if (tempC < 0.0 || tempC > 300.0)
    {
        std::cout << "[Batter] Ошибка: некорректная температура " << tempC << " °C\n";
        return;
    }
    m_temperatureC = tempC;
    std::cout << "[Batter] Тесто нагрето до " << m_temperatureC << " °C\n";
}

bool Batter::CanCookPancake() const
{
    return m_milk.GetAmount() >= 50.0 && m_temperatureC >= 180.0;
}

void Batter::UseForOnePancake()
{
    if (!CanCookPancake())
    {
        std::cout << "[Batter] Нельзя жарить: мало молока или низкая температура\n";
        return;
    }

    m_milk.Consume(50.0);
    m_flour.Consume(30.0);
    std::cout << "[Batter] Израсходовано тесто на один блин\n";
}

} // namespace kitchen