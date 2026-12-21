#pragma once

#include <memory>
#include <string_view>

namespace kitchen {

class ICookingStrategy {
public:
    virtual ~ICookingStrategy() = default;

    [[nodiscard]] virtual int CalculateTime(int baseMinutes) const = 0;
    [[nodiscard]] virtual std::string_view GetName() const = 0;
    [[nodiscard]] virtual std::unique_ptr<ICookingStrategy> Clone() const = 0;
};

class FastCooking final : public ICookingStrategy {
public:
    int CalculateTime(int baseMinutes) const override { return baseMinutes / 2; }
    std::string_view GetName() const override { return "быстрая"; }
    std::unique_ptr<ICookingStrategy> Clone() const override {
        return std::make_unique<FastCooking>();
    }
};

class SlowCooking final : public ICookingStrategy {
public:
    int CalculateTime(int baseMinutes) const override { return baseMinutes * 2; }
    std::string_view GetName() const override { return "медленная"; }
    std::unique_ptr<ICookingStrategy> Clone() const override {
        return std::make_unique<SlowCooking>();
    }
};

} // namespace kitchen