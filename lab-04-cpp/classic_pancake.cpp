#include "classic_pancake.hpp"

#include <iostream>

namespace kitchen {

ClassicPancake::ClassicPancake()
    : BaseDish()
    , m_topping{ "без топпинга" }
{
    std::cout << "ClassicPancake(default): " << GetName() << "\n";
}

ClassicPancake::ClassicPancake(std::string_view name, double price,
                               std::shared_ptr<Batter> batter, std::string_view topping)
    : BaseDish{ name, price, std::move(batter) }
    , m_topping{ topping }
{
    std::cout << "ClassicPancake(param): " << GetName() << "\n";
}

ClassicPancake::ClassicPancake(const ClassicPancake& other)
    : BaseDish{ other }
    , m_topping{ other.m_topping }
{
    std::cout << "ClassicPancake(copy, deep): " << GetName() << "\n";
}

ClassicPancake::ClassicPancake(ClassicPancake&& other) noexcept
    : BaseDish{ std::move(other) }
    , m_topping{ std::move(other.m_topping) }
{
    std::cout << "ClassicPancake(move): " << GetName() << "\n";
}

ClassicPancake::~ClassicPancake() {
    std::cout << "~ClassicPancake: " << GetName() << "\n";
}

int ClassicPancake::GetCookingTimeMinutes() const {
    return 3;
}

std::string ClassicPancake::Describe() const {
    return BaseDish::Describe() + ", топпинг: " + m_topping;
}

std::unique_ptr<BaseDish> ClassicPancake::Clone() const {
    return std::make_unique<ClassicPancake>(*this);
}

void ClassicPancake::ProcessName() const {
    const std::string full = std::string(GetName()) + " с " + m_topping;
    std::cout << "Строка: " << full << "\n";

    const std::string word = "блин";
    const auto pos = full.find(word);
    if (pos != std::string::npos) {
        const std::string part = full.substr(pos, word.size());
        std::cout << "Найдено: \"" << part << "\"\n";
    } else {
        std::cout << "Слово \"блин\" не найдено\n";
    }

    const std::string expected = std::string(GetName()) + " с " + m_topping;
    std::cout << "Сравнение строк: " << (full == expected ? "равны" : "не равны") << "\n";
}

} // namespace kitchen