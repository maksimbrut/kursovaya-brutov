#pragma once

#include "base_dish.hpp"

namespace kitchen {

class ClassicPancake : public BaseDish {
private:
    std::string m_topping;

public:
    ClassicPancake();
    ClassicPancake(std::string_view name, double price,
                   std::shared_ptr<Batter> batter, std::string_view topping);
    ClassicPancake(const ClassicPancake& other);
    ClassicPancake(ClassicPancake&& other) noexcept;
    ClassicPancake& operator=(const ClassicPancake& other) = default;
    ClassicPancake& operator=(ClassicPancake&& other) noexcept = default;
    ~ClassicPancake() override;

    int GetCookingTimeMinutes() const override;
    std::string Describe() const override; // с вызовом BaseDish::Describe()
    std::unique_ptr<BaseDish> Clone() const override;

    void ProcessName() const; // строки: find/substr/конкатенация/сравнение
};

} // namespace kitchen