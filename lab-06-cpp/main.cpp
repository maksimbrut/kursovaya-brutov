#include "classic_pancake.hpp"
#include "filled_pancake.hpp"
#include "rubles.hpp"
#include "percent.hpp"
#include "catalog.hpp"
#include "menu.hpp"

#include <iostream>
#include <memory>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    using namespace kitchen;

    std::cout << "=== 1. Перегрузка функций ===\n";
    auto batter = std::make_shared<Batter>("Тесто для меню", 500.0, 400.0, 3.0);
    batter->HeatTo(190.0);

    Menu menu;
    menu.push_back(std::make_unique<ClassicPancake>(
        "Классический", 80.0, batter, "мёд", std::make_unique<FastCooking>()));
    menu.push_back(std::make_unique<FilledPancake>(
        "С мясом", 120.0, batter, "фарш", std::make_unique<SlowCooking>()));

    if (const auto* found = Find(menu, "Классический")) {
        std::cout << "Найден по имени: " << *found << "\n";
    }
    if (const auto* found = Find(menu, 1)) {
        std::cout << "Найден по номеру: " << *found << "\n";
    }

    std::cout << "\n=== 2. Операторы (Rubles) ===\n";
    Rubles price{ 80 };
    Rubles total = price * 3 + Rubles{ 15, 50 };
    total += Rubles{ 0, 99 };
    std::cout << "Итого: " << total << "\n";
    std::cout << std::boolalpha;
    std::cout << "price < total: " << (price < total) << "\n";
    std::cout << "price == Rubles{80}: " << (price == Rubles{ 80 }) << "\n";

    std::cout << "\n=== 3. Шаблонная функция (Percent) ===\n";
    std::cout << Percent(3, 12) << "%\n";
    std::cout << Percent(1.5, 6.0) << "%\n";

    std::cout << "\n=== 4. Шаблонный класс (Catalog) ===\n";
    Catalog<ClassicPancake> classics{ "Классические" };
    classics.Add(std::make_unique<ClassicPancake>(
        "Обычный", 70.0, batter, "масло", std::make_unique<FastCooking>()));
    classics.Add(std::make_unique<ClassicPancake>(
        "Сладкий", 90.0, batter, "варенье", std::make_unique<FastCooking>()));

    std::cout << "Готовых: " << classics.CountReady() << " из " << classics.Size() << "\n";
    std::cout << classics[0].Describe() << "\n";

    Catalog<IOrderable> all{ "Все заказы" };
    all.TakeAll(classics);
    std::cout << "После TakeAll: all=" << all.Size()
              << ", classics=" << classics.Size() << "\n";

    std::cout << "\n=== Программа завершена ===\n";
    return 0;
}