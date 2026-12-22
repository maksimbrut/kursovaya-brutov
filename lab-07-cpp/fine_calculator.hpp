#pragma once

#include "rubles.hpp"

#include <functional>
#include <utility>

namespace kitchen {

class FineCalculator {
private:
    std::function<Rubles(int)> m_policy;

public:
    explicit FineCalculator(std::function<Rubles(int)> policy)
        : m_policy{ std::move(policy) } {}

    void SetPolicy(std::function<Rubles(int)> policy) {
        m_policy = std::move(policy);
    }

    [[nodiscard]] Rubles FineFor(int minutes) const {
        return m_policy(minutes);
    }
};

} // namespace kitchen