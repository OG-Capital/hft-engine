#pragma once

#include "order.hpp"
#include <map>
#include <vector>

namespace hft {

class OrderBook {
public:
    explicit OrderBook(std::string symbol);

    void add_order(const Order& order);
    bool cancel_order(uint64_t order_id);
    [[nodiscard]] double best_bid() const;
    [[nodiscard]] double best_ask() const;
    [[nodiscard]] double spread() const;
    [[nodiscard]] const std::string& symbol() const noexcept { return symbol_; }

private:
    std::string symbol_;
    std::map<double, std::vector<Order>, std::greater<>> bids_;
    std::map<double, std::vector<Order>> asks_;
};

}  // namespace hft
