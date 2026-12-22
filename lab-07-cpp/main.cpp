#include "classic_pancake.hpp"
#include "filled_pancake.hpp"
#include "menu.hpp"                // ← добавлено: operator<< для BaseDish
#include "fine_calculator.hpp"
#include "order.hpp"
#include "order_registry.hpp"
#include "payment.hpp"

#include <algorithm>
#include <array>
#include <functional>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <ranges>
#include <span>
#include <string>
#include <variant>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace kitchen {

template <typename... Ts>
struct Overloaded : Ts... {
    using Ts::operator()...;
};

enum class GuestCategory { eRegular, eStudent, eStaff };

const std::array<Rubles, 3> DAILY_FINE{
    Rubles{ 10 }, Rubles{ 5 }, Rubles{ 0 }
};

Rubles FinePerMinute(GuestCategory category) {
    return DAILY_FINE[static_cast<std::size_t>(category)];
}

Rubles Total(std::span<const Rubles> amounts) {
    Rubles sum{};
    for (const auto& amount : amounts) {
        sum += amount;
    }
    return sum;
}

} // namespace kitchen

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    using namespace kitchen;

    auto batter = std::make_shared<Batter>("Тесто для меню", 500.0, 400.0, 3.0);
    batter->HeatTo(190.0);

    std::cout << "=== 1. Контейнеры ===\n";

    std::vector<std::unique_ptr<BaseDish>> menu;
    menu.push_back(std::make_unique<ClassicPancake>(
        "Классический", 80.0, batter, "мёд", std::make_unique<FastCooking>()));
    menu.push_back(std::make_unique<FilledPancake>(
        "С мясом", 120.0, batter, "фарш", std::make_unique<SlowCooking>()));
    menu.push_back(std::make_unique<ClassicPancake>(
        "Сладкий", 90.0, batter, "варенье", std::make_unique<FastCooking>()));

    for (const auto& dish : menu) {
        std::cout << *dish << "\n";
    }

    // std::list — очередь гостей
    std::list<std::string> queue{ "Иван", "Мария", "Пётр" };
    queue.push_back("Анна");
    queue.remove("Мария");
    std::cout << "\nОчередь: ";
    for (const auto& name : queue) {
        std::cout << name << " ";
    }
    std::cout << "\n";

    // std::map — долги гостей
    std::map<std::string, Rubles> debts{
        { "Мария", Rubles{ 50 } },
        { "Пётр", Rubles{ 120 } }
    };
    debts["Иван"] += Rubles{ 30 };

    std::cout << "\nДолги:\n";
    for (const auto& [name, debt] : debts) {
        std::cout << name << ": " << debt << "\n";
    }

    // std::array + std::span
    std::vector<Rubles> prices{ Rubles{ 80 }, Rubles{ 120 }, Rubles{ 90 } };
    std::cout << "\nСумма всех цен: " << Total(prices) << "\n";
    std::cout << "Сумма первых двух: " << Total(std::span{ prices }.first(2)) << "\n";
    std::cout << "Штраф студента: " << FinePerMinute(GuestCategory::eStudent) << "\n";

    std::cout << "\n=== 2. Алгоритмы + лямбды ===\n";

    std::ranges::sort(menu, [](const auto& a, const auto& b) {
        return a->GetName() < b->GetName();
    });
    std::cout << "После сортировки по имени:\n";
    for (const auto& dish : menu) {
        std::cout << dish->GetName() << "\n";
    }

    auto found = std::ranges::find_if(menu, [](const auto& dish) {
        return dish->GetName().starts_with("С");
    });
    if (found != menu.end()) {
        std::cout << "Найдено по префиксу: " << **found << "\n";
    }

    auto minIt = std::ranges::min_element(menu, {}, [](const auto& dish) {
        return dish->GetName();
    });
    auto maxIt = std::ranges::max_element(menu, {}, [](const auto& dish) {
        return dish->GetName();
    });
    std::cout << "Мин. имя: " << (*minIt)->GetName() << "\n";
    std::cout << "Макс. имя: " << (*maxIt)->GetName() << "\n";

    const bool hasSweet = std::ranges::any_of(menu, [](const auto& dish) {
        return dish->GetName().find("лад") != std::string::npos;
    });
    std::cout << "Есть сладкое: " << std::boolalpha << hasSweet << "\n";

    // Классические блюда: transform unique_ptr → сырой указатель, затем copy_if
    auto rawPointers = menu | std::views::transform([](const auto& dish) {
        return dish.get();
    });

    std::vector<const BaseDish*> classicDishes;
    std::ranges::copy_if(rawPointers, std::back_inserter(classicDishes),
        [](const BaseDish* dish) {
            return dynamic_cast<const ClassicPancake*>(dish) != nullptr;
        });
    std::cout << "Классических: " << classicDishes.size() << "\n";

    auto longNames = menu
        | std::views::filter([](const auto& dish) {
              return dish->GetName().size() > 8;
          })
        | std::views::transform([](const auto& dish) {
              return std::string(dish->GetName());
          });

    std::cout << "Длинные имена: ";
    for (const auto& name : longNames) {
        std::cout << name << " ";
    }
    std::cout << "\n";

    // remove_if + erase
    std::vector<std::string> temp{ "a", "bb", "ccc", "dddd" };
    auto removed = std::ranges::remove_if(temp, [](const std::string& s) {
        return s.size() <= 2;
    });
    temp.erase(removed.begin(), removed.end());
    std::cout << "После remove_if: ";
    for (const auto& s : temp) {
        std::cout << s << " ";
    }
    std::cout << "\n";

    std::cout << "\n=== 3. std::variant ===\n";
    std::vector<Payment> payments{
        Cash{ Rubles{ 80 } },
        Card{ Rubles{ 120 }, "1234" },
        Waiver{ "сотрудник" }
    };

    for (const auto& payment : payments) {
        std::visit(Overloaded{
            [](const Cash& c) {
                std::cout << "Наличными " << c.amount << "\n";
            },
            [](const Card& c) {
                std::cout << "Картой *" << c.lastDigits << " " << c.amount << "\n";
            },
            [](const Waiver& w) {
                std::cout << "Списано: " << w.reason << "\n";
            }
        }, payment);
    }

    std::cout << "\n=== 4. Захват переменных ===\n";
    int limit = 5;
    auto byValue = [limit](const Order& order) {
        return order.waitMinutes > limit;
    };
    auto byRef = [&limit](const Order& order) {
        return order.waitMinutes > limit;
    };

    std::vector<Order> orders{
        { "Иван", "Классический", 3, false, Rubles{ 80 } },
        { "Мария", "С мясом", 12, false, Rubles{ 120 } },
        { "Пётр", "Сладкий", 7, true, Rubles{ 90 } }
    };

    limit = 10;
    std::cout << "По значению (limit=5): " << std::ranges::count_if(orders, byValue) << "\n";
    std::cout << "По ссылке (limit=10):  " << std::ranges::count_if(orders, byRef) << "\n";

    std::cout << "\n=== 5. [this] в методе ===\n";
    OrderRegistry registry;
    for (const auto& order : orders) {
        registry.Add(order);
    }
    std::cout << "Долго ждут (>5 мин): " << registry.CountLongWaiting() << "\n";

    std::cout << "\n=== 6. std::function в поле ===\n";
    FineCalculator calc{ [](int minutes) {
        return Rubles{ 10 } * minutes;
    } };
    std::cout << "Штраф 8 мин: " << calc.FineFor(8) << "\n";
    calc.SetPolicy([](int minutes) {
        return Rubles{ 5 } * minutes;
    });
    std::cout << "Новый штраф 8 мин: " << calc.FineFor(8) << "\n";

    std::cout << "\n=== 7. Обобщённая лямбда ===\n";
    auto printAll = [](const auto& container) {
        for (const auto& item : container) {
            std::cout << item << "; ";
        }
        std::cout << "\n";
    };
    printAll(prices);
    printAll(queue);

    std::cout << "\n=== Программа завершена ===\n";
    return 0;
}