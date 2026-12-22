#include "automat.hpp"
#include <iostream>
#include <utility>

namespace kitchen {

BlinnayaAutomat::BlinnayaAutomat(std::string_view id, std::weak_ptr<Batter> batter)
    : m_id{ id }, m_batter{ std::move(batter) }, m_pancakesCooked{ 0 }
{
    std::cout << "[Automat] Создан автомат " << m_id << "\n";
}

BlinnayaAutomat::~BlinnayaAutomat()
{
    std::cout << "[Automat] Уничтожен автомат " << m_id
              << " (тесто НЕ уничтожается — агрегация через weak_ptr)\n";
}

void BlinnayaAutomat::CookPancake()
{
    if (auto batter = m_batter.lock()) {
        if (!batter->CanCookPancake()) {
            std::cout << "[Automat] " << m_id << ": невозможно пожарить блин (нарушено правило)\n";
            return;
        }
        batter->UseForOnePancake();
        ++m_pancakesCooked;
        std::cout << "[Automat] " << m_id << " пожарил блин. Всего: " << m_pancakesCooked << "\n";
    } else {
        std::cout << "[Automat] Тесто уже уничтожено (weak_ptr истёк)\n";
    }
}

void BlinnayaAutomat::Diagnose() const
{
    std::cout << "[Automat] Диагностика " << m_id << ": ";
    if (auto batter = m_batter.lock()) {
        std::cout << "тесто '" << batter->GetName()
                  << "', молока " << batter->GetMilkAmount()
                  << " мл, готовность: " << (batter->CanCookPancake() ? "да" : "нет") << "\n";
    } else {
        std::cout << "тесто не подключено или уничтожено\n";
    }
}

void BlinnayaAutomat::SetBatter(std::weak_ptr<Batter> batter)
{
    m_batter = std::move(batter);
}

} // namespace kitchen