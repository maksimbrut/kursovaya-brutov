#include "automat.hpp"
#include "batter.hpp"
#include "ingredient.hpp"

#include <iostream>

int main()
{
    std::cout << "=== 1. Статическая инициализация и композиция ===\n";
    {
        kitchen::Batter batter("Основное тесто", 500.0, 400.0, 3.0);
        batter.Mix();
        batter.HeatTo(190.0);
        batter.UseForOnePancake();
        batter.UseForOnePancake();

        // Проверка правила: низкая температура
        batter.HeatTo(100.0);
        batter.UseForOnePancake(); // отказ
    }
    std::cout << "--- Блок завершён: тесто и ингредиенты уничтожены (композиция) ---\n\n";

    std::cout << "=== 2. Агрегация, динамика, ссылка и указатель ===\n";
    kitchen::Batter* externalBatter = new kitchen::Batter("Внешнее тесто", 300.0, 250.0, 2.0);
    externalBatter->HeatTo(185.0);

    kitchen::Batter& refBatter = *externalBatter; // ссылка
    kitchen::Batter* ptrBatter = externalBatter;  // указатель

    refBatter.Mix();
    ptrBatter->UseForOnePancake();
    std::cout << "Молока осталось: " << externalBatter->GetMilkAmount() << " мл\n";

    {
        kitchen::BlinnayaAutomat automat("A-01", externalBatter);
        automat.Diagnose();
        automat.CookPancake(); // корректно
        automat.CookPancake(); // ещё раз

        externalBatter->HeatTo(100.0); // нарушение правила
        automat.CookPancake();         // отказ
    }
    std::cout << "--- Автомат уничтожен, внешнее тесто ещё живо (агрегация) ---\n";
    externalBatter->Mix(); // доказываем, что объект жив
    std::cout << "Молока осталось: " << externalBatter->GetMilkAmount() << " мл\n";

    delete externalBatter;
    externalBatter = nullptr;

    std::cout << "\n=== 3. Динамический массив объектов (new Batter[2]) ===\n";
    {
        kitchen::Batter* batch = new kitchen::Batter[2];
        batch[0].HeatTo(190.0);
        batch[0].UseForOnePancake();
        batch[1].HeatTo(180.0);
        batch[1].UseForOnePancake();
        delete[] batch;
        batch = nullptr;
    }

    std::cout << "\n=== 4. Массив динамических объектов (new Batter*[2]) ===\n";
    {
        kitchen::Batter** shelf = new kitchen::Batter*[2];
        shelf[0] = new kitchen::Batter("Тесто 1", 200.0, 150.0, 1.0);
        shelf[1] = new kitchen::Batter("Тесто 2", 150.0, 100.0, 1.0);

        shelf[0]->HeatTo(190.0);
        shelf[0]->UseForOnePancake();
        shelf[1]->HeatTo(180.0);
        shelf[1]->UseForOnePancake();

        delete shelf[0];
        delete shelf[1];
        delete[] shelf;
        shelf = nullptr;
    }

    std::cout << "\n=== Программа завершена ===\n";
    return 0;
}