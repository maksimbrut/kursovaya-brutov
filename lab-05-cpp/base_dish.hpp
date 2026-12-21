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
    std::shared_ptr<Batter> m_batter;

public:
    BaseDish();
    BaseDish(std::string_view name, double basePrice, std::shared_ptr<Batter> batter);
    BaseDish(BaseDish&& other) noexcept;
    BaseDish& operator=(BaseDish&& other) noexcept;
    virtual ~BaseDish() noexcept;

    virtual int GetCookingTimeMinutes() const = 0;
    virtual std::unique_ptr<BaseDish> Clone() const = 0;
    virtual std::string Describe() const;
    virtual void TryCook();

    [[nodiscard]] std::string GetKind() const { return "блюдо"; } // невиртуальный (раннее связывание)

    [[nodiscard]] std::string_view GetName() const { return m_name; }
    [[nodiscard]] double GetBasePrice() const { return m_basePrice; }
    [[nodiscard]] int GetInventoryNumber() const { return m_inventoryNumber; }
    [[nodiscard]] std::shared_ptr<Batter> GetBatter() const { return m_batter; }

    static int NextInventoryNumber();

protected:
    [[nodiscard]] std::string Header() const;
    bool m_ordered{ false };

    BaseDish(const BaseDish& other);
    BaseDish& operator=(const BaseDish& other);
};

} // namespace kitchen