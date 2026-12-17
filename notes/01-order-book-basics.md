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
Covered by the test `Matching.WorkedExampleFromSession1`.

Resting sells, in arrival order: A = 200 @ 10102, B = 100 @ 10102, C = 300 @ 10103.
Incoming: **buy 350 @ 10102**.

| Step | Fills against | Qty | Price | Incoming qty left |
|---|---|---|---|---|
| 1 | A (best price, arrived first) | 200 | 10102 | 150 |
| 2 | B (same price, arrived later) | 100 | 10102 | 50 |
| 3 | C is above the buyer's limit, so matching stops | 0 | - | 50 |

The leftover 50 rests as a buy. Best bid is now 10102 and best ask is 10103.

## Design decisions
- Price as `int64_t` ticks.
- **v0 storage: one `std::vector<Order>` per side** (`buy_orders_`, `sell_orders_`).
  This is deliberately the simplest structure that passes the current tests. It will
  be replaced. Each new order is appended to its side (`push_back`), and nothing is sorted.
- `best_bid()` / `best_ask()` return `std::optional<Price>`, so an empty side is
  `std::nullopt` instead of a magic value like 0 or -1 (prices can be ≤ 0 on some instruments).
- The best-price scan starts from the **first order's price**, not from a guessed sentinel.
- Query methods are `const`, because reading the book must not change it.
- `add_limit` **returns the trades it caused** (`std::vector<Trade>`). An empty vector means
  the order didn't cross.
- Matching kept the v0 vectors. Time priority comes from arrival order: `push_back` adds new
  orders at the end, and the strict `<` / `>` comparison keeps the earlier order on a tie.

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

### 2026-12-17: Matching ✅ (7/7 tests pass)
What I built:
- `types.hpp`: `Trade` (`buy_id`, `sell_id`, `price`, `qty`).
- `add_limit` now matches before it rests an order:
  1. Pick the opposite side (a buy matches against sells, and the reverse).
  2. Find the best resting order. Stop if its price doesn't cross.
  3. Trade `min(incoming, resting)` at the **resting** price and record a `Trade`.
  4. Erase the resting order if it is fully filled. Repeat until nothing is left or nothing crosses.
  5. Rest any leftover quantity on the order's own side.
- 4 new tests: non-crossing order rests, trade at the resting price, the worked example
  (time priority + leftover), incoming sell sweeping two bid prices.

This resolves two limitations from 2026-12-10: crossing orders now trade, and price-time
priority is applied.

C++ used in this session:
- Lambda with `[&]`: a small local function that can use the surrounding variables (`order`).
- `auto& x = cond ? a : b;`: a reference to one of two vectors, so edits change the real book.
- `erase` invalidates references to the erased element and those after it, so `resting`
  must not be used after the erase.

Known limitations:
- Each fill costs O(n) twice: the scan for the best order, then `erase` shifting the elements after it.
- No cancel, no market orders, no quantity per price level.
- Leftover quantity is only tested indirectly: the tests check the best price, not how much remains.

Small cleanups:
- `trades_` in `OrderBook` is never used (`add_limit` uses a local `trades`).
- `#include "algorithm"` should be `#include <algorithm>`: angle brackets are for standard headers.

## Next session: start here
**First: refactor storage to `std::map`. Then: cancel by order id.**

1. Prepare, with the vectors still in place:
   - Remove the unused `trades_`, and change `"algorithm"` to `<algorithm>`.
   - Add a test for leftover quantity: after a partial fill, send a second order and check
     the size of the trade it gets.
   - Commit, so the vector version is saved for the Phase 2 benchmarks.
2. Refactor: one map per side, from price to a FIFO queue of orders. No behavior changes, so
   all tests should pass unedited.
   - `std::greater<Price>` on bids makes `begin()` the best price on both sides.
   - The two maps then have different types, so `auto& x = cond ? sells : buys;` won't compile.
     Option: move the matching loop into a template helper that accepts either map.
   - Erase a price level when its last order fills, or `best_bid` / `best_ask` will report a
     price with no orders.
   - Queue type: `std::list` iterators stay valid when other orders are removed, which helps
     cancel later. `std::deque` is enough for matching alone.
3. Cancel by order id (roadmap item), test first:
   - Add an order, cancel it, expect that side to be empty. Then try an unknown id, and an
     order that was already filled.
   - Decide what `cancel` returns, so the caller can tell "cancelled" from "not found".
   - The map doesn't find orders by id. Start with a search; the O(1) lookup is a Phase 2 item.

## Questions to revisit
- Is a vector + linear scan ever acceptable? (Hint: Phase 2 benchmarks; small books, cache locality.)
- Should `add_limit` reject bad input (qty ≤ 0, duplicate ids)? How should it report that?
