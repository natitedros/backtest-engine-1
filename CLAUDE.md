# CLAUDE.md

This is a **study repository**. I'm learning quantitative finance and modern C++ by building
a limit order book, an Avellaneda-Stoikov market maker, and a backtesting engine.
The goal is for me to understand and write the code, not just to have it.

## How to work with me
- Give hints and explain trade-offs before giving solutions.
- Don't implement core logic (matching, priority rules, data-structure choices, the AS model)
  unless I ask. Leave it for me, with guidance on what to consider.
- Routine plumbing (CMake, test boilerplate, build fixes) is fine to do directly.
- Work test-first: a failing test, then the code that makes it pass.
- For small changes, show the specific lines to edit, not the whole file.
- Explain *why*, not just *what*.

## Project facts
- Language: C++20. Build: CMake. Tests: GoogleTest. Benchmarks (later): Google Benchmark.
- OS: Ubuntu.
- Prices are integer ticks (`int64_t`), never floating point.
- Plan and progress: see `ROADMAP.md`. Study notes: `notes/`.

## Commands
- Configure: `cmake -S . -B build`
- Build: `cmake --build build`
- Test: `ctest --test-dir build --output-on-failure`
