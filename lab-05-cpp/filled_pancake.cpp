#include "filled_pancake.hpp"
#include "exceptions.hpp"

#include <iostream>

namespace kitchen {

FilledPancake::FilledPancake()
    : BaseDish()
    , m_filling{ "без начинки" }
    , m_strategy{ nullptr }
{
    std::cout << "FilledPancake(default): " << GetName() << "\n";
}

FilledPancake::FilledPancake(std::string_view name, double price,
                             std::shared_ptr<Batter> batter, std::string_view filling,
                             std::unique_ptr<ICookingStrategy> strategy)
    : BaseDish{ name, price, std::move(batter) }
    , m_filling{ filling }
    , m_strategy{ std::move(strategy) }
{
    std::cout << "FilledPancake(param): " << GetName() << "\n";
}

FilledPancake::~FilledPancake() noexcept {
    std::cout << "~FilledPancake: " << GetName() << "\n";
}

int FilledPancake::GetCookingTimeMinutes() const {
    const int base = 5;
    return m_strategy ? m_strategy->CalculateTime(base) : base;
}

std::string FilledPancake::Describe() const {
    return "Фаршированный блин \"" + std::string(GetName()) + "\" с " + m_filling +
           ", время " + std::to_string(GetCookingTimeMinutes()) + " мин, стратегия: " +
           (m_strategy ? std::string(m_strategy->GetName()) : "нет");
}

std::unique_ptr<BaseDish> FilledPancake::Clone() const {
    std::unique_ptr<ICookingStrategy> clonedStrategy;
    if (m_strategy) {
        clonedStrategy = m_strategy->Clone();
    }
    return std::make_unique<FilledPancake>(
        GetName(), GetBasePrice(), GetBatter(), m_filling, std::move(clonedStrategy));
}

void FilledPancake::Order(std::string_view guest) {
    if (!IsReadyToOrder()) {
        throw CookingRuleViolation("Нельзя заказать: блюдо не готово");
    }
    m_ordered = true;
    std::cout << "Заказан блин \"" << GetName() << "\" для " << guest << "\n";
}

void FilledPancake::Serve() {
    if (!m_ordered) {
        throw CookingRuleViolation("Нельзя подать: блюдо не заказано");
    }
    std::cout << "Подан блин \"" << GetName() << "\"\n";
    m_ordered = false;
}

bool FilledPancake::IsReadyToOrder() const {
    const auto batter = GetBatter();
    return m_strategy != nullptr && batter != nullptr && batter->CanCookPancake();
}

void FilledPancake::SetStrategy(std::unique_ptr<ICookingStrategy> strategy) {
    m_strategy = std::move(strategy);
}

} // namespace kitchen