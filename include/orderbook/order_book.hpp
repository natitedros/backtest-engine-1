#pragma once
// ^ "include guard": stops this header from being pasted twice into one .cpp
//   if several files include it. Every header you write should start with this.

#include <optional>   // std::optional<T> : "a T, or nothing"
#include <vector>     // std::vector<T>   : growable array

#include "orderbook/types.hpp"   // Order, Side, Price, Quantity, OrderId

namespace ob {
// Everything below must live inside namespace ob, because the test does
// `using namespace ob;` and then writes `OrderBook`, `Side::Buy`, etc.

// =============================================================================
// TODO(human): declare the OrderBook class here.
// =============================================================================
//

class OrderBook {
    private:
        std::vector<Order> buy_orders_;
        std::vector<Order> sell_orders_;
    public:
        std::vector<Trade> add_limit(const Order& order);
        std::optional<Price> best_bid() const;
        std::optional<Price> best_ask() const;
};

} // namespace ob
