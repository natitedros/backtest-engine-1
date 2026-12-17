#pragma once
#include <cstdint>

namespace ob {

using Price    = std::int64_t;   // in ticks: 101.02 with 1 tick = $0.01 -> 10102
using Quantity = std::int64_t;
using OrderId  = std::uint64_t;

enum class Side { Buy, Sell };

struct Order {
    OrderId  id;
    Side     side;
    Price    price;
    Quantity qty;
};

struct Trade {
    OrderId  buy_id;
    OrderId  sell_id;
    Price    price;
    Quantity qty;
};

} // namespace ob