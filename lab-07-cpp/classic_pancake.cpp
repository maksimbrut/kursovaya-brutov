#include "classic_pancake.hpp"
#include "exceptions.hpp"

#include <iostream>

namespace kitchen {

ClassicPancake::ClassicPancake()
    : BaseDish()
    , m_topping{ "без топпинга" }
    , m_strategy{ nullptr }
{
    std::cout << "ClassicPancake(default): " << GetName() << "\n";
}

ClassicPancake::ClassicPancake(std::string_view name, double price,
                               std::shared_ptr<Batter> batter, std::string_view topping,
                               std::unique_ptr<ICookingStrategy> strategy)
    : BaseDish{ name, price, std::move(batter) }
    , m_topping{ topping }
    , m_strategy{ std::move(strategy) }
{
    std::cout << "ClassicPancake(param): " << GetName() << "\n";
}

ClassicPancake::~ClassicPancake() noexcept {
    std::cout << "~ClassicPancake: " << GetName() << "\n";
}

int ClassicPancake::GetCookingTimeMinutes() const {
    const int base = 3;
    return m_strategy ? m_strategy->CalculateTime(base) : base;
}

std::string ClassicPancake::Describe() const {
    return BaseDish::Describe() + ", топпинг: " + m_topping +
           ", стратегия: " + (m_strategy ? std::string(m_strategy->GetName()) : "нет");
}

std::unique_ptr<BaseDish> ClassicPancake::Clone() const {
    std::unique_ptr<ICookingStrategy> clonedStrategy;
    if (m_strategy) {
        clonedStrategy = m_strategy->Clone();
    }
    return std::make_unique<ClassicPancake>(
        GetName(), GetBasePrice(), GetBatter(), m_topping, std::move(clonedStrategy));
}

void ClassicPancake::Order(std::string_view guest) {
    if (!IsReadyToOrder()) {
        throw CookingRuleViolation("Нельзя заказать: блюдо не готово");
    }
    m_ordered = true;
    std::cout << "Заказан блин \"" << GetName() << "\" для " << guest << "\n";
}

void ClassicPancake::Serve() {
    if (!m_ordered) {
        throw CookingRuleViolation("Нельзя подать: блюдо не заказано");
    }
    std::cout << "Подан блин \"" << GetName() << "\"\n";
    m_ordered = false;
}

bool ClassicPancake::IsReadyToOrder() const {
    const auto batter = GetBatter();
    return m_strategy != nullptr && batter != nullptr && batter->CanCookPancake();
}

void ClassicPancake::SetStrategy(std::unique_ptr<ICookingStrategy> strategy) {
    m_strategy = std::move(strategy);
}

} // namespace kitchen