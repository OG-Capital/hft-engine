#pragma once

#include <cstdint>
#include <chrono>
#include <string>

namespace hft {

enum class Side : uint8_t {
    Buy = 0,
    Sell = 1
};

enum class OrderType : uint8_t {
    Limit = 0,
    Market = 1,
    Stop = 2,
    StopLimit = 3
};

struct Order {
    uint64_t id;
    std::string symbol;
    Side side;
    OrderType type;
    double price;
    double quantity;
    double filled;
    std::chrono::nanoseconds timestamp;

    [[nodiscard]] double remaining() const noexcept {
        return quantity - filled;
    }

    [[nodiscard]] bool is_filled() const noexcept {
        return filled >= quantity;
    }
};

}  // namespace hft
