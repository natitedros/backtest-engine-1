# Session 01: Order book basics

Date: 2026-12-10 · Phase 1

## Key ideas
- **Limit order**: buy/sell up to a quantity at a stated price or better. If it can't fill
  right away, it **rests** in the book.
- **Market order**: fill now at whatever prices are available. It never rests.
- **Bid** = highest resting buy price. **Ask** = lowest resting sell price.
- **Spread** = ask − bid. **Mid** = (bid + ask) / 2.
- **Depth** = how much quantity rests at each price level.
- **Price-time priority**: better price fills first; at the same price, earlier order fills
  first (FIFO). Arriving early at a price gives you queue position, and market makers
  care a lot about that.
- **Crossing**: an incoming buy at a price ≥ best ask (or sell ≤ best bid) trades immediately.
  It fills at the *resting* order's price, so the resting order sets the price.
- **Ticks**: prices are integers counting the minimum price step (e.g. 1 tick = $0.01),
  so there are no floating-point comparison bugs.

## Worked example
(fill in from the session)

## Design decisions
- Price as `int64_t` ticks.
- **v0 storage: one `std::vector<Order>` per side** (`buy_orders_`, `sell_orders_`).
  This is deliberately the simplest structure that passes the current tests. It will
  be replaced. Each new order is appended to its side (`push_back`), and nothing is sorted.
- `best_bid()` / `best_ask()` return `std::optional<Price>`, so an empty side is
  `std::nullopt` instead of a magic value like 0 or -1 (prices can be ≤ 0 on some instruments).
- The best-price scan starts from the **first order's price**, not from a guessed sentinel.
- Query methods are `const`, because reading the book must not change it.

## Progress log
### 2026-12-10: Resting orders + best bid/ask ✅ (3/3 tests pass)
What I built:
- `include/orderbook/types.hpp`: `Price`, `Quantity`, `OrderId`, `Side` (enum class), `Order`.
- `include/orderbook/order_book.hpp`: `OrderBook` class declaration.
- `src/order_book.cpp`:
  - `add_limit(const Order&)`: routes the order to the buy or sell vector by `side`.
  - `best_bid()`: linear scan for the **max** buy price. O(n).
  - `best_ask()`: linear scan for the **min** sell price. O(n).
- Tests: empty book, single resting buy, highest bid / lowest ask among several orders.

C++ refreshers from this session:
- Header **declares**, `.cpp` **defines** (`ReturnType ClassName::fn(...) const { ... }`).
  The signatures must match exactly, including `const` and `&`.
- `#pragma once` guards a header against being included twice.
- `const Order&`: pass by read-only reference, with no copy made.
- `enum class` values need the full name: `Side::Buy`.
- Returning a plain `Price` from a function declared to return `std::optional<Price>`
  wraps it automatically.
- A class ends with `};`. Don't forget the semicolon.

Known limitations (planned, to be fixed in the next steps):
- `best_bid` / `best_ask` are O(n) and almost the same code. That suggests a sorted
  container would fit better.
- No price levels and no FIFO, so price-time priority can't be applied yet.
- No matching: an order that crosses the spread just rests (the book can end up "crossed").
- No cancel, no quantity tracking per level.

## Next session: start here
Roadmap item: **Matching: incoming order crosses the spread, fills against the opposite side.**
1. Write a failing test first, e.g. resting sell @10100 qty 100, then an incoming buy
   @10100 qty 100. Expect both sides to be empty afterwards.
2. Revisit storage: matching needs "best price first, then oldest first".
   Consider `std::map<Price, std::deque<Order>>` per side (with `std::greater<Price>`
   for bids so `begin()` is the best price on both sides). Watch out: `map::operator[]`
   inserts missing keys, so it can't be used in `const` methods.
3. Rerun the existing 3 tests after the change. They should still pass.

## Questions to revisit
- Is a vector + linear scan ever acceptable? (Hint: Phase 2 benchmarks; small books, cache locality.)
- Should `add_limit` reject bad input (qty ≤ 0, duplicate ids)? How should it report that?
