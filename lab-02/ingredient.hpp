#pragma once

#include <string>
#include <string_view>

namespace kitchen
{

class Ingredient
{
private:
    std::string m_name{ "Неизвестно" };
    double m_amount{ 0.0 };
    std::string m_unit{ "ед." };

public:
    Ingredient(std::string_view name, double amount, std::string_view unit);
    Ingredient();

    ~Ingredient();

    [[nodiscard]] std::string_view GetName() const { return m_name; }
    [[nodiscard]] double GetAmount() const { return m_amount; }
    [[nodiscard]] std::string_view GetUnit() const { return m_unit; }

    void Add(double amount);
    void Consume(double amount);
};

} // namespace kitchen