#pragma once

#include "batter.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace kitchen {

class BaseDish {
private:
    inline static int m_lastNumber{ 0 };
    int m_inventoryNumber{};
    std::string m_name;
    double m_basePrice{};
    std::shared_ptr<Batter> m_batter; // агрегация: блюдо использует тесто

public:
    BaseDish();
    BaseDish(std::string_view name, double basePrice, std::shared_ptr<Batter> batter);
    BaseDish(const BaseDish& other);              // глубокая копия (свой Batter)
    BaseDish(BaseDish&& other) noexcept;          // перемещение
    BaseDish& operator=(const BaseDish& other);
    BaseDish& operator=(BaseDish&& other) noexcept;
    virtual ~BaseDish();

    virtual int GetCookingTimeMinutes() const = 0;
    virtual std::string Describe() const;
    virtual std::unique_ptr<BaseDish> Clone() const = 0;

    [[nodiscard]] std::string_view GetName() const { return m_name; }
    [[nodiscard]] double GetBasePrice() const { return m_basePrice; }
    [[nodiscard]] int GetInventoryNumber() const { return m_inventoryNumber; }
    [[nodiscard]] std::shared_ptr<Batter> GetBatter() const { return m_batter; }

    static int NextInventoryNumber();

protected:
    // нужен наследникам, снаружи вызывать нельзя
    [[nodiscard]] std::string Header() const;
};

} // namespace kitchen