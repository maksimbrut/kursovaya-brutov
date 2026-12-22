#pragma once

#include "rubles.hpp"

#include <string>

namespace kitchen {

struct Order {
    std::string guest;
    std::string dishName;
    int waitMinutes{ 0 };
    bool served{ false };
    Rubles price{};
};

} // namespace kitchen