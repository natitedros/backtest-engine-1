// define two separate queues for buy and sell
// define functions best bid, best ask, add limit order
#include <algorithm>
#include "orderbook/order_book.hpp"
// ^ The .cpp includes its own header so the compiler can check that what you
//   define here matches what you declared there (same names, params, const).

namespace ob {

// =============================================================================
// Define the three member functions you declared in order_book.hpp.
// =============================================================================


std::vector<Trade> OrderBook::add_limit(const Order& order) {

    std::vector<Trade> trades; 
    auto& opposite_order = (order.side == Side::Buy) ? sell_orders_ : buy_orders_;
    Quantity incoming_qty = order.qty;

    auto best_index = [&](const std::vector<Order>& v) {
        std::size_t best = 0;
        for (std::size_t i = 1; i < v.size(); ++i) {
            bool better = (order.side == Side::Buy) ? v[i].price < v[best].price   // buying: want the lowest ask
                                                    : v[i].price > v[best].price;  // selling: want the highest bid
            if (better) best = i;   // strict comparison, so ties keep the earlier order (time priority)
        }
        return best;
    };

    while (incoming_qty > 0 && !opposite_order.empty()) {
    std::size_t idx = best_index(opposite_order);
    Order& resting = opposite_order[idx];

        bool crosses = (order.side == Side::Buy) ? order.price >= resting.price
                                                : order.price <= resting.price;
        if (!crosses) break;
            
        Quantity trade_qty = std::min(incoming_qty, resting.qty);
        OrderId buy_id  = (order.side == Side::Buy) ? order.id : resting.id;
        OrderId sell_id = (order.side == Side::Buy) ? resting.id : order.id;
        trades.push_back({buy_id, sell_id, resting.price, trade_qty});
        incoming_qty -= trade_qty;
        resting.qty -= trade_qty;

        if (resting.qty == 0) opposite_order.erase(opposite_order.begin() + idx);
    }

    if (incoming_qty > 0) {
        Order remaining_order = order;
        remaining_order.qty = incoming_qty;
        if (order.side == Side::Buy) {
            buy_orders_.push_back(remaining_order);
        } else {
            sell_orders_.push_back(remaining_order);
        }
    }

    return trades;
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
