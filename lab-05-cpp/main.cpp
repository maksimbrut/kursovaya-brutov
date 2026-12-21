#include "automat.hpp"
#include "classic_pancake.hpp"
#include "filled_pancake.hpp"
#include "i_orderable.hpp"
#include "exceptions.hpp"

#include <iostream>
#include <memory>
#include <string_view>

#ifdef _WIN32
#include <windows.h>
#endif

void ProcessOrder(kitchen::IOrderable& item, std::string_view guest) {
    if (item.IsReadyToOrder()) {
        item.Order(guest);
        item.Serve();
    } else {
        std::cout << "Нельзя обработать заказ\n";
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    using namespace kitchen;

    std::cout << "=== 0. Функционал ЛР3 (Batter, BlinnayaAutomat) ===\n";
    {
        auto batter = std::make_shared<Batter>("Тесто для меню", 500.0, 400.0, 3.0);
        batter->HeatTo(190.0);
        BlinnayaAutomat automat("A-01", batter);
        automat.Diagnose();
        automat.CookPancake();
    }
    std::cout << "--- Блок ЛР3 завершён ---\n\n";

    std::cout << "=== 1. Интерфейс + множественное наследование ===\n";
    {
        auto batter = std::make_shared<Batter>("Тесто для заказов", 500.0, 400.0, 3.0);
        batter->HeatTo(190.0);

        ClassicPancake classic("Классический", 80.0, batter, "мёд",
                               std::make_unique<FastCooking>());
        FilledPancake filled("Фаршированный", 120.0, batter, "фарш",
                             std::make_unique<SlowCooking>());

        ProcessOrder(classic, "Иван");
        ProcessOrder(filled, "Мария");
    }
    std::cout << "--- Блок заказов завершён ---\n\n";

    std::cout << "=== 2. Раннее и позднее связывание ===\n";
    {
        auto batter = std::make_shared<Batter>("Тесто для связывания", 500.0, 400.0, 3.0);
        batter->HeatTo(190.0);

        std::unique_ptr<BaseDish> basePtr = std::make_unique<ClassicPancake>(
            "Тест", 70.0, batter, "масло", std::make_unique<SlowCooking>());

        std::cout << "GetKind() через BaseDish*: " << basePtr->GetKind() << "\n";
        std::cout << "Describe() через BaseDish*: " << basePtr->Describe() << "\n";
    }
    std::cout << "--- Блок связывания завершён ---\n\n";

    std::cout << "=== 3. dynamic_cast ===\n";
    {
        auto batter = std::make_shared<Batter>("Тесто для dynamic_cast", 500.0, 400.0, 3.0);
        batter->HeatTo(190.0);

        std::unique_ptr<BaseDish> basePtr = std::make_unique<ClassicPancake>(
            "Для dynamic_cast", 70.0, batter, "масло", std::make_unique<FastCooking>());

        if (auto* orderable = dynamic_cast<IOrderable*>(basePtr.get())) {
            std::cout << "Объект реализует IOrderable\n";
            orderable->Order("Мария");
            orderable->Serve();
        } else {
            std::cout << "Объект НЕ реализует IOrderable\n";
        }
    }
    std::cout << "--- Блок dynamic_cast завершён ---\n\n";

    std::cout << "=== 4. Динамическое конфигурирование ===\n";
    {
        auto batter = std::make_shared<Batter>("Тесто для конфигурирования", 500.0, 400.0, 3.0);
        batter->HeatTo(190.0);

        ClassicPancake configured("Конфигурируемый", 90.0, batter, "сгущёнка",
                                  std::make_unique<FastCooking>());
        std::cout << "Время (быстрая): " << configured.GetCookingTimeMinutes() << " мин\n";
        configured.SetStrategy(std::make_unique<SlowCooking>());
        std::cout << "Время (медленная): " << configured.GetCookingTimeMinutes() << " мин\n";
    }
    std::cout << "--- Блок конфигурирования завершён ---\n\n";

    std::cout << "=== 5. Исключения ===\n";
    {
        try {
            auto badBatter = std::make_shared<Batter>("Плохое тесто", 100.0, 20.0, 1.0);
            badBatter->HeatTo(100.0);
            ClassicPancake bad("Плохой", 50.0, badBatter, "ничего",
                               std::make_unique<SlowCooking>());
            bad.TryCook();
        } catch (const CookingRuleViolation& e) {
            std::cout << "Перехвачено правило: " << e.what() << "\n";
        } catch (const std::exception& e) {
            std::cout << "Другая ошибка: " << e.what() << "\n";
        }

        try {
            auto goodBatter = std::make_shared<Batter>("Хорошее тесто", 500.0, 400.0, 3.0);
            goodBatter->HeatTo(190.0);
            ClassicPancake good("Хороший", 85.0, goodBatter, "варенье",
                                std::make_unique<FastCooking>());
            good.TryCook();
            good.Order("Анна");
            good.Serve();
        } catch (const CookingRuleViolation& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }

    std::cout << "\n=== Программа завершена ===\n";
    return 0;
}