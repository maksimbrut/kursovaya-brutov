#pragma once

#include "order.hpp"

#include <algorithm>
#include <vector>

namespace kitchen {

class OrderRegistry {
private:
    int m_graceMinutes{ 5 };
    std::vector<Order> m_orders;

public:
    void Add(Order order) {
        m_orders.push_back(std::move(order));
    }

    [[nodiscard]] std::size_t CountLongWaiting() const {
        return static_cast<std::size_t>(std::ranges::count_if(
            m_orders, [this](const Order& order) {
                return order.waitMinutes > m_graceMinutes; // this->m_graceMinutes
            }));
    }

    [[nodiscard]] const std::vector<Order>& GetOrders() const {
        return m_orders;
    }
};

} // namespace kitchen