#include "automat.hpp"
#include "batter.hpp"
#include <iostream>
#include <memory>
#include <windows.h>

int main()
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    std::cout << "=== 1. unique_ptr: один владелец, уничтожение при выходе из блока ===\n";
    {
        auto batter = std::make_unique<kitchen::Batter>("Уникальное тесто", 400.0, 300.0, 2.0);
        batter->HeatTo(190.0);
        batter->UseForOnePancake();

        auto moved = std::move(batter);
        std::cout << "После move исходный unique_ptr пуст? " << (batter == nullptr) << "\n";
        moved->Mix();
    }
    std::cout << "--- Блок unique_ptr завершён ---\n\n";

    std::cout << "=== 2. shared_ptr: несколько владельцев, use_count ===\n";
    auto sharedBatter = std::make_shared<kitchen::Batter>("Общее тесто", 500.0, 400.0, 3.0);
    std::cout << "use_count после создания: " << sharedBatter.use_count() << "\n";
    {
        auto copy = sharedBatter;
        std::cout << "use_count внутри блока: " << sharedBatter.use_count() << "\n";
        copy->HeatTo(185.0);
    }
    std::cout << "use_count после блока: " << sharedBatter.use_count() << "\n";

    std::cout << "\n=== 3. weak_ptr: агрегация (автомат не владеет) ===\n";
    {
        kitchen::BlinnayaAutomat automat("A-01", sharedBatter);
        automat.Diagnose();
        automat.CookPancake();
        automat.CookPancake();
        sharedBatter->HeatTo(100.0);
        automat.CookPancake();
    }
    std::cout << "Автомат уничтожен, shared_ptr ещё жив. use_count = " << sharedBatter.use_count() << "\n";

    std::cout << "\n=== 4. weak_ptr после уничтожения последнего владельца ===\n";
    kitchen::BlinnayaAutomat observer("Наблюдатель", sharedBatter);
    sharedBatter.reset();
    observer.Diagnose();
    observer.CookPancake();

    std::cout << "\n=== 5. Массивы через unique_ptr ===\n";
    auto batch = std::make_unique<kitchen::Batter[]>(2);
    batch[0].HeatTo(190.0);
    batch[0].UseForOnePancake();
    batch[1].HeatTo(180.0);

    std::unique_ptr<kitchen::Batter> shelf[2];
    shelf[0] = std::make_unique<kitchen::Batter>("Тесто 1", 200.0, 150.0, 1.0);
    shelf[1] = std::make_unique<kitchen::Batter>("Тесто 2", 150.0, 100.0, 1.0);
    shelf[0]->HeatTo(190.0);
    shelf[0]->UseForOnePancake();

    std::cout << "\n=== Программа завершена ===\n";
    return 0;
}