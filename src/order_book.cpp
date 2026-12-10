// define two separate queues for buy and sell
// define functions best bid, best ask, add limit order

#include "orderbook/order_book.hpp"
// ^ The .cpp includes its own header so the compiler can check that what you
//   define here matches what you declared there (same names, params, const).

namespace ob {

// =============================================================================
// Define the three member functions you declared in order_book.hpp.
// =============================================================================
//
void OrderBook::add_limit(const Order& order) {
    if (order.side == Side::Buy) {
        buy_orders_.push_back(order);
    } else if (order.side == Side::Sell) {
        sell_orders_.push_back(order);
    }
}

std::optional<Price> OrderBook::best_bid() const {
    if (buy_orders_.empty()) {
        return std::nullopt; // No buy orders
    }
    Price best_price = buy_orders_[0].price;
    for (const Order& o : buy_orders_) {
        if (o.price > best_price) {
            best_price = o.price;
        }
    }
    return best_price;
}

std::optional<Price> OrderBook::best_ask() const {
    if (sell_orders_.empty()) {
        return std::nullopt; // No sell orders
    }
    Price best_price = sell_orders_[0].price;
    for (const Order& o : sell_orders_) {
        if (o.price < best_price) {
            best_price = o.price;
        }
    }
    return best_price;
}

} // namespace ob
