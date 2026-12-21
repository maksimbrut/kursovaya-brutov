#pragma once

#include "batter.hpp"
#include <memory>
#include <string>
#include <string_view>

namespace kitchen {

class BlinnayaAutomat {
private:
    std::string m_id{ "A-00" };
    std::weak_ptr<Batter> m_batter; // агрегация — не владеет
    int m_pancakesCooked{ 0 };

public:
    BlinnayaAutomat(std::string_view id, std::weak_ptr<Batter> batter);
    ~BlinnayaAutomat();

    void CookPancake();
    void Diagnose() const;
    void SetBatter(std::weak_ptr<Batter> batter);

    [[nodiscard]] int GetCookedCount() const { return m_pancakesCooked; }
};

} // namespace kitchen