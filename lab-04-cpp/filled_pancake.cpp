#include "filled_pancake.hpp"

#include <iostream>

namespace kitchen {

FilledPancake::FilledPancake()
    : BaseDish()
    , m_filling{ "без начинки" }
{
    std::cout << "FilledPancake(default): " << GetName() << "\n";
}

FilledPancake::FilledPancake(std::string_view name, double price,
                             std::shared_ptr<Batter> batter, std::string_view filling)
    : BaseDish{ name, price, std::move(batter) }
    , m_filling{ filling }
{
    std::cout << "FilledPancake(param): " << GetName() << "\n";
}

FilledPancake::FilledPancake(const FilledPancake& other)
    : BaseDish{ other }
    , m_filling{ other.m_filling }
{
    std::cout << "FilledPancake(copy, deep): " << GetName() << "\n";
}

FilledPancake::FilledPancake(FilledPancake&& other) noexcept
    : BaseDish{ std::move(other) }
    , m_filling{ std::move(other.m_filling) }
{
    std::cout << "FilledPancake(move): " << GetName() << "\n";
}

FilledPancake::~FilledPancake() {
    std::cout << "~FilledPancake: " << GetName() << "\n";
}

int FilledPancake::GetCookingTimeMinutes() const {
    return 5;
}

std::string FilledPancake::Describe() const {
    return "Фаршированный блин \"" + std::string(GetName()) + "\" с " + m_filling +
           ", время " + std::to_string(GetCookingTimeMinutes()) + " мин";
}

std::unique_ptr<BaseDish> FilledPancake::Clone() const {
    return std::make_unique<FilledPancake>(*this);
}

} // namespace kitchen