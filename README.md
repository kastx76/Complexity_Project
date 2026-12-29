# Smart Delivery Planner — ACAP Mini Project

**National School of Cybersecurity (NSCS / ENSC)** — 3rd Year, Foundation Training Department  
**Module:** ACAP (Analysis and Complexity of Algorithms / Paradigms)  
**Language:** C++17 (core algorithms & benchmarks) + Python 3 (plotting)

A modular C++17 solver for daily courier delivery planning that implements and benchmarks six algorithmic paradigms—**Divide & Conquer**, **Greedy**, **Dynamic Programming**, **Backtracking**, **Branch & Bound**, and **Randomized / Probabilistic Models**—on a shared customer and road-network data model.

---

## 1. Prerequisites

* **C++ Compiler:** `g++` supporting C++17 or newer (`g++ >= 9.0`)
* **Build Tool:** GNU `make`
* **Python (for report figures only):** Python 3 with `pandas` and `matplotlib` (`pip install pandas matplotlib`)

---

## 2. Repository Structure

```text
smart-delivery-planner/
├── README.md                     # Build, test, benchmark & CLI run instructions
├── Makefile                      # Pattern-based build rules (`make <filename>`)
├── src/
│   ├── main.cpp                  # Unified CLI demo running all modules on an instance
│   ├── core/
│   │   ├── models.hpp            # Shared entities: Customer, Depot, Vehicle, RoadEdge, Instance
│   │   ├── instance_io.hpp/.cpp  # Instance parser/serializer & fixed-seed generator
│   │   └── metrics.hpp           # std::chrono steady_clock timer, counters & CSV logger
│   ├── module_a/                 # Divide & Conquer (A1–A4)
│   ├── module_b/                 # Greedy Algorithms (B1–B4)
│   ├── module_c/                 # Dynamic Programming (C1–C5)
│   ├── module_d/                 # Backtracking (D1–D3)
│   ├── module_e/                 # Branch & Bound (E1–E5)
│   └── module_f/                 # Randomized & Probabilistic Models (F1–F7)
├── tests/
│   ├── test_runner.hpp           # Lightweight assertion macros (zero external dependencies)
│   └── test_module_*.cpp         # Unit tests & cross-validation checks (>= 5 tests/module)
├── benchmarks/
│   ├── run_benchmarks.cpp        # Reproducible multi-run benchmarks exporting to results/*.csv
│   └── plot_results.py           # Generates log-log, semi-log & 95% CI plots into report/figures/
├── data/                         # Generated benchmark instances
├── results/                      # Raw benchmark CSV outputs
└── report/                       # Technical report (LaTeX) & generated figures
```

---

## 3. Building & Running

All build commands are run from the **project root**. The `Makefile` compiles any target file containing `int main()` into `./bin/<filename>` while automatically linking `src/core/*.cpp` and `src/module_*/*.cpp`.

### Build & Run Unit Tests
Compile and run any module's test suite individually:
```bash
make test_module_a
./bin/test_module_a
```
*(Replace `test_module_a` with `test_module_b` through `test_module_f` as each module is completed.)*

### Build & Run the Full Planner Demo
```bash
make main
./bin/main data/instance_20.csv
```

### Reproduce All Benchmarks & Plots
```bash
make run_benchmarks
./bin/run_benchmarks
python3 benchmarks/plot_results.py
```

### Compile a Standalone Scratch File
To compile an isolated `.cpp` file without linking the project modules:
```bash
make single FILE=path/to/scratch.cpp
./bin/scratch
```

### Clean Build Artifacts
```bash
make clean
```

---

## 4. Modules Implemented

| Module | Paradigm | Tasks Covered |
| :--- | :--- | :--- |
| **Module A** | Divide & Conquer | **A1** $O(n \log n)$ closest pair, **A2** $O(n^2)$ brute-force reference, **A3** hybrid merge/quicksort with insertion-sort cutoff, **A4** inversion count |
| **Module B** | Greedy Algorithms | **B1** interval scheduling, **B2** Kruskal & Prim MST, **B3** fractional knapsack, **B4** counter-example & optimality gap study |
| **Module C** | Dynamic Programming | **C1** 0/1 knapsack (top-down, bottom-up, 1D), **C2** Floyd-Warshall vs. Dijkstra, **C3** Levenshtein address deduplication, **C4** weighted interval scheduling, **C5** Held-Karp TSP |
| **Module D** | Backtracking | **D1** exact TSP ($n \le 12$), **D2** constrained driver-zone assignment, **D3** TSP with time windows (TSPTW) |
| **Module E** | Branch & Bound | **E1** reduced-cost-matrix TSP, **E2** 1-tree lower-bound TSP, **E3** assignment problem, **E4** 0/1 knapsack B&B, **E5** DFS / BFS / best-first comparison |
| **Module F** | Randomized & Probabilistic | **F1** Las Vegas quicksort & closest pair, **F2** Monte Carlo late-delivery probability, **F3** TSP heuristics & simulated annealing, **F4** probabilistic shortest path *(+ optional F5–F7)* |

---

## 5. Reproducibility & Experimental Setup

* **Fixed Random Seeds:** All synthetic instances (`n = 8, 10, 12, 15, 20` and `n = 100, 1,000, 10,000`) and randomized trials (30+ runs per experiment) use deterministic `std::mt19937` seeds logged in `results/` and documented in the report.
* **Timing:** Measured using `std::chrono::steady_clock` after a warm-up pass, alongside machine-independent counters (comparisons, DP cells filled, search nodes explored/pruned).
* **Test Environment:** *(Fill in your CPU, RAM, OS, and `g++ --version` before submission)*