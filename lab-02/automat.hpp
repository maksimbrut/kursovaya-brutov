#pragma once

#include "batter.hpp"

#include <string>
#include <string_view>

namespace kitchen
{

class BlinnayaAutomat
{
private:
    std::string m_id{ "A-00" };
    Batter* m_batter{ nullptr }; // агрегация: не владеет объектом
    int m_pancakesCooked{ 0 };

public:
    BlinnayaAutomat(std::string_view id, Batter* batter);

    ~BlinnayaAutomat();

    void CookPancake();
    void Diagnose() const;
    void SetBatter(Batter* batter);

    [[nodiscard]] int GetCookedCount() const { return m_pancakesCooked; }
};

} // namespace kitchen