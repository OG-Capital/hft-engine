#include "order_book.hpp"
#include <algorithm>
#include <limits>
#include <utility>

namespace hft {

OrderBook::OrderBook(std::string symbol) : symbol_(std::move(symbol)) {}

void OrderBook::add_order(const Order& order) {
    if (order.side == Side::Buy) {
        bids_[order.price].push_back(order);
    } else {
        asks_[order.price].push_back(order);
    }
}

bool OrderBook::cancel_order(uint64_t order_id) {
    auto try_remove = [order_id](auto& levels) {
        for (auto it = levels.begin(); it != levels.end(); ) {
            auto& queue = it->second;
            auto rm = std::remove_if(queue.begin(), queue.end(),
                [order_id](const Order& o) { return o.id == order_id; });
            if (rm != queue.end()) {
                queue.erase(rm, queue.end());
                if (queue.empty()) {
                    it = levels.erase(it);
                }
                return true;
            }
            ++it;
        }
        return false;
    };
    return try_remove(bids_) || try_remove(asks_);
}

double OrderBook::best_bid() const {
    if (bids_.empty()) return 0.0;
    return bids_.begin()->first;
}

double OrderBook::best_ask() const {
    if (asks_.empty()) return std::numeric_limits<double>::infinity();
    return asks_.begin()->first;
}

double OrderBook::spread() const {
    auto bid = best_bid();
    auto ask = best_ask();
    if (bid == 0.0 || ask == std::numeric_limits<double>::infinity()) {
        return 0.0;
    }
    return ask - bid;
}

}  // namespace hft
