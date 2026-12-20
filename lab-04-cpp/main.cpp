#include "automat.hpp"
#include "base_dish.hpp"
#include "batter.hpp"
#include "classic_pancake.hpp"
#include "filled_pancake.hpp"

#include <iostream>
#include <memory>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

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

    std::cout << "=== 1. Порядок конструкторов и деструкторов ===\n";
    {
        auto batter = std::make_shared<Batter>("Основное тесто", 400.0, 300.0, 2.0);
        batter->HeatTo(190.0);

        ClassicPancake p("Классический блин", 80.0, batter, "сгущёнка");
        std::cout << p.Describe() << "\n";
        p.ProcessName();
    }
    std::cout << "--- Блок завершён ---\n\n";

    std::cout << "=== 2. Полиморфизм и виртуальный деструктор ===\n";
    {
        auto batter = std::make_shared<Batter>("Общее тесто", 500.0, 400.0, 3.0);
        batter->HeatTo(190.0);

        std::vector<std::unique_ptr<BaseDish>> menu;
        menu.push_back(std::make_unique<ClassicPancake>("Блин обычный", 70.0, batter, "масло"));
        menu.push_back(std::make_unique<FilledPancake>("Блин с мясом", 120.0, batter, "фарш"));

        for (const auto& dish : menu) {
            std::cout << dish->Describe() << "\n";
        }
    }
    std::cout << "--- Меню уничтожено (виртуальные деструкторы) ---\n\n";

    std::cout << "=== 3. Поверхностная и глубокая копия ===\n";
    {
        auto sharedBatter = std::make_shared<Batter>("Общее тесто", 500.0, 400.0, 3.0);
        sharedBatter->HeatTo(190.0);

        ClassicPancake original("Оригинал", 90.0, sharedBatter, "мёд");
        ClassicPancake shallow("Копия (shallow)", 90.0, sharedBatter, "мёд"); // делят один Batter
        auto deep = original.Clone(); // глубокое копирование: свой Batter

        sharedBatter->UseForOnePancake(); // молоко 400 → 350, только у общих

        std::cout << "Оригинал:     " << original.Describe() << "\n";
        std::cout << "Shallow:      " << shallow.Describe() << "\n";
        std::cout << "Deep (Clone): " << deep->Describe() << "\n";
    }
    std::cout << "--- Копии уничтожены ---\n\n";

    std::cout << "=== 4. this, присваивание, статические члены ===\n";
    {
        auto batter = std::make_shared<Batter>("Тесто", 300.0, 250.0, 2.0);
        batter->HeatTo(185.0);

        ClassicPancake a("A", 50.0, batter, "x");
        ClassicPancake b("B", 60.0, batter, "y");
        a = a; // самоприсваивание: this == &other
        a = b; // глубокое присваивание
        std::cout << "a после a = b: " << a.Describe() << "\n";
        std::cout << "Инв. номера: a=" << a.GetInventoryNumber()
                  << ", b=" << b.GetInventoryNumber() << "\n";
        std::cout << "Следующий инв. номер: " << BaseDish::NextInventoryNumber() << "\n";
    }
    std::cout << "--- Блок завершён ---\n\n";

    std::cout << "=== 5. Перемещение (move) ===\n";
    {
        auto batter = std::make_shared<Batter>("Тесто для move", 400.0, 300.0, 2.0);
        batter->HeatTo(190.0);

        ClassicPancake src("Перемещаемый", 100.0, batter, "ягоды");
        ClassicPancake dst = std::move(src);
        std::cout << "dst: " << dst.Describe() << "\n";
        std::cout << "src после move: " << src.Describe() << "\n";
    }
    std::cout << "--- Блок завершён ---\n\n";

    std::cout << "=== Программа завершена ===\n";
    return 0;
}