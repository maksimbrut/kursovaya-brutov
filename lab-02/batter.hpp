#pragma once

#include "ingredient.hpp"

#include <string>
#include <string_view>

namespace kitchen
{

class Batter
{
private:
    std::string m_name{ "Пустое тесто" };
    Ingredient m_flour;     // композиция: часть неотделима от целого
    Ingredient m_milk;
    Ingredient m_eggs;
    double m_temperatureC{ 20.0 };

public:
    Batter(std::string_view name, double flourG, double milkMl, double eggsCount);
    Batter();

    ~Batter();

    void Mix();
    void HeatTo(double tempC);
    [[nodiscard]] bool CanCookPancake() const;
    void UseForOnePancake();

    [[nodiscard]] double GetMilkAmount() const { return m_milk.GetAmount(); }
    [[nodiscard]] std::string_view GetName() const { return m_name; }
};

} // namespace kitchen