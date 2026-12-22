#pragma once

#include <string_view>

namespace kitchen {

class IOrderable {
public:
    virtual ~IOrderable() = default;

    virtual void Order(std::string_view guest) = 0;
    virtual void Serve() = 0;
    [[nodiscard]] virtual bool IsReadyToOrder() const = 0;
};

} // namespace kitchen