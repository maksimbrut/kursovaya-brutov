#pragma once

#include <stdexcept>
#include <string>

namespace kitchen {

class CookingRuleViolation : public std::runtime_error {
public:
    explicit CookingRuleViolation(const std::string& message)
        : std::runtime_error(message) {}
};

} // namespace kitchen