#include "base_dish.hpp"
#include "exceptions.hpp"

#include <iostream>

namespace kitchen {

int BaseDish::NextInventoryNumber() {
    return ++m_lastNumber;
}

BaseDish::BaseDish()
    : m_inventoryNumber{ NextInventoryNumber() }
    , m_name{ "Без названия" }
    , m_basePrice{ 0.0 }
    , m_batter{ nullptr }
{
    std::cout << "BaseDish(default): " << m_name << " (#" << m_inventoryNumber << ")\n";
}

BaseDish::BaseDish(std::string_view name, double basePrice, std::shared_ptr<Batter> batter)
    : m_inventoryNumber{ NextInventoryNumber() }
    , m_name{ name }
    , m_basePrice{ basePrice }
    , m_batter{ std::move(batter) }
{
    std::cout << "BaseDish(param): " << m_name << " (#" << m_inventoryNumber << ")\n";
}

BaseDish::BaseDish(BaseDish&& other) noexcept
    : m_inventoryNumber{ other.m_inventoryNumber }
    , m_name{ std::move(other.m_name) }
    , m_basePrice{ other.m_basePrice }
    , m_batter{ std::move(other.m_batter) }
{
    other.m_inventoryNumber = 0;
    other.m_name = "<перемещено>";
    other.m_basePrice = 0.0;
    std::cout << "BaseDish(move): " << m_name << "\n";
}

BaseDish& BaseDish::operator=(BaseDish&& other) noexcept {
    if (this == &other) return *this;
    m_inventoryNumber = other.m_inventoryNumber;
    m_name = std::move(other.m_name);
    m_basePrice = other.m_basePrice;
    m_batter = std::move(other.m_batter);
    other.m_inventoryNumber = 0;
    other.m_name = "<перемещено>";
    other.m_basePrice = 0.0;
    std::cout << "BaseDish(move-assign): " << m_name << "\n";
    return *this;
}

BaseDish::BaseDish(const BaseDish& other)
    : m_inventoryNumber{ NextInventoryNumber() }
    , m_name{ other.m_name }
    , m_basePrice{ other.m_basePrice }
    , m_batter{ other.m_batter ? std::make_shared<Batter>(*other.m_batter) : nullptr }
{
    std::cout << "BaseDish(copy, deep): " << m_name << " (#" << m_inventoryNumber << ")\n";
}

BaseDish& BaseDish::operator=(const BaseDish& other) {
    if (this == &other) return *this;
    m_name = other.m_name;
    m_basePrice = other.m_basePrice;
    m_batter = other.m_batter ? std::make_shared<Batter>(*other.m_batter) : nullptr;
    std::cout << "BaseDish(copy-assign): " << m_name << "\n";
    return *this;
}

BaseDish::~BaseDish() noexcept {
    std::cout << "~BaseDish: " << m_name << " (#" << m_inventoryNumber << ")\n";
}

std::string BaseDish::Header() const {
    return m_name + " [инв. " + std::to_string(m_inventoryNumber) + "]";
}

std::string BaseDish::Describe() const {
    std::string batterInfo;
    if (m_batter) {
        batterInfo = "тесто '" + std::string(m_batter->GetName()) + "', молоко " +
                     std::to_string(static_cast<int>(m_batter->GetMilkAmount())) + " мл";
    } else {
        batterInfo = "без теста";
    }
    return Header() + ", " + batterInfo + ", время " +
           std::to_string(GetCookingTimeMinutes()) + " мин, цена " +
           std::to_string(static_cast<int>(m_basePrice)) + " руб.";
}

void BaseDish::TryCook() {
    if (!m_batter) {
        throw CookingRuleViolation("Нет теста для блюда \"" + m_name + "\"");
    }
    if (!m_batter->CanCookPancake()) {
        throw CookingRuleViolation("Нарушено правило: мало молока или низкая температура для \"" + m_name + "\"");
    }
    if (GetCookingTimeMinutes() > 10) {
        throw CookingRuleViolation("Слишком долгое время готовки для \"" + m_name + "\"");
    }
    std::cout << "Жарим \"" << m_name << "\"...\n";
}

} // namespace kitchen