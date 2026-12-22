#pragma once

#include "rubles.hpp"

#include <string>
#include <variant>

namespace kitchen {

struct Cash {
    Rubles amount;
};

struct Card {
    Rubles amount;
    std::string lastDigits;
};

struct Waiver {
    std::string reason;
};

using Payment = std::variant<Cash, Card, Waiver>;

} // namespace kitchen