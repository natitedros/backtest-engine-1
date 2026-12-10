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
- (add as you go)

## Questions to revisit
-
