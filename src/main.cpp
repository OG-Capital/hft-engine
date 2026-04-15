#include "order.hpp"
#include "order_book.hpp"
#include <iostream>
#include <chrono>

int main() {
    using namespace hft;
    using namespace std::chrono;

    OrderBook book("BTC-USD");

    Order buy{
        .id = 1,
        .symbol = "BTC-USD",
        .side = Side::Buy,
        .type = OrderType::Limit,
        .price = 65000.0,
        .quantity = 0.5,
        .filled = 0.0,
        .timestamp = duration_cast<nanoseconds>(steady_clock::now().time_since_epoch())
    };

    Order sell{
        .id = 2,
        .symbol = "BTC-USD",
        .side = Side::Sell,
        .type = OrderType::Limit,
        .price = 65100.0,
        .quantity = 0.3,
        .filled = 0.0,
        .timestamp = duration_cast<nanoseconds>(steady_clock::now().time_since_epoch())
    };

    book.add_order(buy);
    book.add_order(sell);

    std::cout << "symbol: " << book.symbol() << "\n"
              << "best bid: " << book.best_bid() << "\n"
              << "best ask: " << book.best_ask() << "\n"
              << "spread:   " << book.spread() << "\n";

    return 0;
}
