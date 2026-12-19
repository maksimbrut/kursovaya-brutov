#include "automat.hpp"

#include <iostream>

namespace kitchen
{

BlinnayaAutomat::BlinnayaAutomat(std::string_view id, Batter* batter)
    : m_id{ id }
    , m_batter{ batter }
    , m_pancakesCooked{ 0 }
{
    std::cout << "[Automat] Создан автомат " << m_id << "\n";
}

BlinnayaAutomat::~BlinnayaAutomat()
{
    std::cout << "[Automat] Уничтожен автомат " << m_id
              << " (тесто НЕ уничтожается — агрегация)\n";
    m_batter = nullptr;
}

void BlinnayaAutomat::CookPancake()
{
    if (!m_batter)
    {
        std::cout << "[Automat] Нет теста в автомате\n";
        return;
    }

    if (!m_batter->CanCookPancake())
    {
        std::cout << "[Automat] " << m_id << ": невозможно пожарить блин (нарушено правило)\n";
        return;
    }

    m_batter->UseForOnePancake();
    ++m_pancakesCooked;
    std::cout << "[Automat] " << m_id << " пожарил блин. Всего: " << m_pancakesCooked << "\n";
}

void BlinnayaAutomat::Diagnose() const
{
    std::cout << "[Automat] Диагностика " << m_id << ": ";
    if (!m_batter)
    {
        std::cout << "тесто не подключено\n";
        return;
    }

    std::cout << "тесто '" << m_batter->GetName()
              << "', молока " << m_batter->GetMilkAmount()
              << " мл, готовность: " << (m_batter->CanCookPancake() ? "да" : "нет") << "\n";
}

void BlinnayaAutomat::SetBatter(Batter* batter)
{
    m_batter = batter;
}

} // namespace kitchen