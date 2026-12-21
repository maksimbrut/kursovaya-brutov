#pragma once

#include "base_dish.hpp"
#include "i_cooking_strategy.hpp"
#include "i_orderable.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace kitchen {

class FilledPancake final : public BaseDish, public IOrderable {
private:
    std::string m_filling;
    std::unique_ptr<ICookingStrategy> m_strategy;

public:
    FilledPancake();
    FilledPancake(std::string_view name, double price, std::shared_ptr<Batter> batter,
                  std::string_view filling, std::unique_ptr<ICookingStrategy> strategy);
    FilledPancake(const FilledPancake&) = delete;
    FilledPancake& operator=(const FilledPancake&) = delete;
    FilledPancake(FilledPancake&&) noexcept = default;
    FilledPancake& operator=(FilledPancake&&) noexcept = default;
    ~FilledPancake() noexcept override;

    int GetCookingTimeMinutes() const override;
    std::string Describe() const override;
    std::unique_ptr<BaseDish> Clone() const override;

    void Order(std::string_view guest) override;
    void Serve() override;
    [[nodiscard]] bool IsReadyToOrder() const override;

    void SetStrategy(std::unique_ptr<ICookingStrategy> strategy);

    [[nodiscard]] std::string GetKind() const { return "фаршированный блин"; }
};

} // namespace kitchen