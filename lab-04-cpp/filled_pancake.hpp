#pragma once

#include "base_dish.hpp"

namespace kitchen {

class FilledPancake final : public BaseDish { // final — дальше наследоваться нельзя
private:
    std::string m_filling;

public:
    FilledPancake();
    FilledPancake(std::string_view name, double price,
                  std::shared_ptr<Batter> batter, std::string_view filling);
    FilledPancake(const FilledPancake& other);
    FilledPancake(FilledPancake&& other) noexcept;
    FilledPancake& operator=(const FilledPancake& other) = default;
    FilledPancake& operator=(FilledPancake&& other) noexcept = default;
    ~FilledPancake() override;

    int GetCookingTimeMinutes() const override;
    std::string Describe() const override; // полностью своя реализация
    std::unique_ptr<BaseDish> Clone() const override;
};

} // namespace kitchen