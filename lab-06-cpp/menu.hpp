#pragma once

#include "base_dish.hpp"

#include <memory>
#include <ostream>
#include <string_view>
#include <vector>

namespace kitchen {

using Menu = std::vector<std::unique_ptr<BaseDish>>;

inline const BaseDish* Find(const Menu& menu, std::string_view name) {
    for (const auto& dish : menu) {
        if (dish->GetName() == name) {
            return dish.get();
        }
    }
    return nullptr;
}

inline const BaseDish* Find(const Menu& menu, int inventoryNumber) {
    for (const auto& dish : menu) {
        if (dish->GetInventoryNumber() == inventoryNumber) {
            return dish.get();
        }
    }
    return nullptr;
}

inline std::ostream& operator<<(std::ostream& out, const BaseDish& dish) {
    return out << dish.Describe(); // внутри — позднее связывание
}

} // namespace kitchen