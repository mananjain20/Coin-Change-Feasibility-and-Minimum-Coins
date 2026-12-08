# Coin Change: Greedy vs. Dynamic Programming

A C++ study comparing the **Greedy** and **Dynamic Programming (DP)** approaches to the minimum coin change problem, along with correctness validation, counterexample search, unit tests, and performance benchmarks.

## Files

| File | Description |
| :--- | :--- |
| `coin_change.cpp` | Interactive CLI program that takes coin denominations and a target amount, then runs both Greedy and DP and prints the coin counts and coins used. |
| `validation.cpp` | Exhaustively validates `dynamicProgramming` against an independent BFS (`independentSearch`) across all non-empty subsets of `{1..6}` and targets `0..30`. |
| `greedy_check.cpp` | Exhaustively searches all non-empty subsets of `{1..6}` and targets `1..30` to count cases where Greedy is suboptimal or fails when DP succeeds. |
| `tests.cpp` | Unit test suite verifying `greedy` and `dynamicProgramming` on 7 specific edge cases and counterexamples (`-1` for impossible). |
| `benchmark.cpp` | Benchmarks Greedy and DP runtime (average of 5 runs) on coins `{1, 5, 10, 25, 50}` for targets `100` to `100,000`. |
| `benchmark_v2.cpp` | Extended benchmark adding targets `1,000,000` and `10,000,000`, inner-loop operation counts (`GreedyOps`, `DPOps`), and DP table memory usage (`DPBytes`). |

## How to Compile and Run

Compile with any C++17 compiler (e.g., `g++`):

```bash
# Interactive coin change solver
g++ -std=c++17 coin_change.cpp -o coin_change
./coin_change

# Unit tests
g++ -std=c++17 tests.cpp -o tests
./tests

# DP validation against BFS
g++ -std=c++17 validation.cpp -o validation
./validation

# Greedy counterexample search
g++ -std=c++17 greedy_check.cpp -o greedy_check
./greedy_check

# Original benchmark
g++ -std=c++17 -O2 benchmark.cpp -o benchmark
./benchmark

# Extended benchmark (operations & memory)
g++ -std=c++17 -O2 benchmark_v2.cpp -o benchmark_v2
./benchmark_v2
```
