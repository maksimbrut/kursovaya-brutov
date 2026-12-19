#include "ingredient.hpp"
#include <windows.h>
#include <iostream>

int main()
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    std::cout << "=== 1. Статическая инициализация ===" << std::endl;
    {
        kitchen::Ingredient flour("Мука", 500.0, "г");
        std::cout << "Ингредиент: " << flour.GetName()
                  << ", количество: " << flour.GetAmount()
                  << " " << flour.GetUnit() << std::endl;

        flour.Add(100.0);
        std::cout << "После Add(100): " << flour.GetAmount() << " " << flour.GetUnit() << std::endl;

        flour.Consume(150.0);
        std::cout << "После Consume(150): " << flour.GetAmount() << " " << flour.GetUnit() << std::endl;

        // Проверка правила: попытка израсходовать больше, чем есть
        flour.Consume(1000.0);
        std::cout << "После неудачного Consume(1000): " << flour.GetAmount() << " " << flour.GetUnit() << std::endl;

        // Проверка правила: добавить отрицательное количество
        flour.Add(-50.0);
        std::cout << "После Add(-50): " << flour.GetAmount() << " " << flour.GetUnit() << std::endl;
    }
    std::cout << "--- Блок завершён: ингредиент уничтожен ---\n\n";

    std::cout << "=== 2. Динамическая инициализация, указатель и ссылка ===" << std::endl;
    kitchen::Ingredient* milk = new kitchen::Ingredient("Молоко", 200.0, "мл");

    kitchen::Ingredient& refMilk = *milk; // ссылка
    kitchen::Ingredient* ptrMilk = milk;  // указатель

    refMilk.Consume(50.0);
    ptrMilk->Add(30.0);
    std::cout << "Молоко: " << ptrMilk->GetAmount() << " " << ptrMilk->GetUnit() << std::endl;

    delete milk;
    milk = nullptr;

    std::cout << "\n=== 3. Динамический массив объектов (new Ingredient[2]) ===" << std::endl;
    {
        kitchen::Ingredient* batch = new kitchen::Ingredient[2];
        batch[0].Add(10.0);
        batch[1].Add(20.0);
        std::cout << "batch[0]: " << batch[0].GetAmount()
                  << ", batch[1]: " << batch[1].GetAmount() << std::endl;
        delete[] batch;
        batch = nullptr;
    }

    std::cout << "\n=== 4. Массив динамических объектов (new Ingredient*[2]) ===" << std::endl;
    {
        kitchen::Ingredient** shelf = new kitchen::Ingredient*[2];
        shelf[0] = new kitchen::Ingredient("Сахар", 100.0, "г");
        shelf[1] = new kitchen::Ingredient("Соль", 50.0, "г");

        shelf[0]->Consume(10.0);
        shelf[1]->Add(5.0);
        std::cout << "Сахар: " << shelf[0]->GetAmount()
                  << ", Соль: " << shelf[1]->GetAmount() << std::endl;

        delete shelf[0];
        delete shelf[1];
        delete[] shelf;
        shelf = nullptr;
    }

    std::cout << "\n=== Программа завершена ===" << std::endl;
    return 0;
}