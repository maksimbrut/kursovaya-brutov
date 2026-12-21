#pragma once

#include "base_dish.hpp"
#include "i_cooking_strategy.hpp"
#include "i_orderable.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace kitchen {

class ClassicPancake : public BaseDish, public IOrderable {
private:
    std::string m_topping;
    std::unique_ptr<ICookingStrategy> m_strategy;

public:
    ClassicPancake();
    ClassicPancake(std::string_view name, double price, std::shared_ptr<Batter> batter,
                   std::string_view topping, std::unique_ptr<ICookingStrategy> strategy);
    ClassicPancake(const ClassicPancake&) = delete;
    ClassicPancake& operator=(const ClassicPancake&) = delete;
    ClassicPancake(ClassicPancake&&) noexcept = default;
    ClassicPancake& operator=(ClassicPancake&&) noexcept = default;
    ~ClassicPancake() noexcept override;

    int GetCookingTimeMinutes() const override;
    std::string Describe() const override;
    std::unique_ptr<BaseDish> Clone() const override;

    void Order(std::string_view guest) override;
    void Serve() override;
    [[nodiscard]] bool IsReadyToOrder() const override;

    void SetStrategy(std::unique_ptr<ICookingStrategy> strategy);

    [[nodiscard]] std::string GetKind() const { return "классический блин"; } // скрывает BaseDish::GetKind
};

} // namespace kitchen