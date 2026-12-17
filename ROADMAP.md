# Roadmap: Quant Math + C++ Order Book / Backtesting Engine

Goal: build a C++ limit order book, an Avellaneda-Stoikov market-making module, and an
event-driven backtesting engine, while learning the math behind each piece.
Each phase pairs one idea with the code that uses it. Read only what the build needs.

Target: about 10 weeks. Phases 3 and 4 will slow down during the spring semester (capstone).

---

## Phase 1: How markets work + the order book (about 2 weeks)

**Concepts**
- [ &check; ] Limit orders vs. market orders (and IOC / cancel)
- [ ] Bid, ask, spread, mid price, depth
- [ ] Price-time priority (FIFO within a price level)
- [ ] Queue position and why it matters to market makers
- [ ] Ticks: why prices are stored as integers

**Read**
- Larry Harris, *Trading and Exchanges*: early chapters on order types and market structure only

**Build** (test-first, GoogleTest + CMake, Ubuntu)
- [ &check; ] Project skeleton: CMake, GoogleTest, one passing test
- [ &check; ] Core types: `Side`, `Price` (int ticks), `Quantity`, `OrderId`, `Order`
- [ &check; ] Add a resting limit order; query best bid / best ask
- [ &check; ] Matching: incoming order crosses the spread, fills against the opposite side
- [ &check; ] Partial fills and multi-level sweeps
- [ ] Cancel by order id
- [ ] Market orders
- [ &check; ] Trade events emitted for every fill

**Done when:** every behavior above has a test, and the README explains the design.

---

## Phase 2: Probability for markets + making it fast (about 2 weeks)

**Concepts**
- [ ] Random walks and Brownian motion (intuition first)
- [ ] Poisson processes: how order arrivals are modeled
- [ ] Expectation, variance, conditional expectation drills
- [ ] A light first look at Itô's lemma

**Read**
- Xinfeng Zhou, *A Practical Guide to Quantitative Finance Interviews* (green book):
  probability and stochastic-process chapters, as daily drills

**Build**
- [ ] Benchmark harness (Google Benchmark): orders/sec, latency per operation
- [ ] Compare `std::map` price levels vs. array-indexed levels
- [ ] O(1) cancel (order id → location lookup)
- [ ] Object pool for orders (avoid allocation on the hot path)
- [ ] Write the numbers into the README

---

## Phase 3: Market making + Avellaneda-Stoikov (about 3 weeks)

**Concepts**
- [ ] Why market makers quote both sides; how they earn the spread
- [ ] Inventory risk
- [ ] Adverse selection (Glosten-Milgrom and Kyle, intuition level)
- [ ] Avellaneda-Stoikov: derive the reservation price r = s − qγσ²(T−t)
- [ ] Derive the optimal total spread γσ²(T−t) + (2/γ)·ln(1 + γ/k)
- [ ] Fill intensity λ(δ) = A·e^(−kδ): what A and k mean

**Read**
- Avellaneda & Stoikov (2008), "High-frequency trading in a limit order book"
- Cartea, Jaimungal & Penalva, *Algorithmic and High-Frequency Trading*: market-making chapter

**Build**
- [ ] Simulator: mid price as Brownian motion, Poisson fills
- [ ] AS agent quoting into the simulator
- [ ] Baseline: naive fixed-spread quoter
- [ ] Compare PnL, inventory, and their spread across many runs; plot them

---

## Phase 4: The backtesting engine (about 3 weeks)

**Concepts**
- [ ] Event-driven architecture (event queue, handlers, clock)
- [ ] Market data replay
- [ ] Simulating latency and fills realistically
- [ ] Look-ahead bias and how to avoid it
- [ ] Metrics: Sharpe ratio, max drawdown, fill rate

**Read**
- Scott Meyers, *Effective Modern C++*, alongside the build

**Build**
- [ ] Load LOBSTER sample data
- [ ] Replay through the order book
- [ ] Plug in the AS module as a strategy
- [ ] Metrics report
- [ ] Final README with results and design write-up

---

## Session log

| # | Date | Phase | Topic | Notes file |
|---|------|-------|-------|------------|
| 1 | 2026-12-10 | 1 | Order book anatomy, price-time priority, project skeleton | notes/01-order-book-basics.md |
