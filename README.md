# Digital Library Search & Recommendation Engine

> **Project 17 · CSEG3053 — Design and Analysis of Algorithms**
> A modular, menu-driven C application that maps core DAA techniques onto the real problems of a campus library.

| | |
|---|---|
| **Author** | Aryan Kumar Maurya |
| **SAP ID** | 590022160 |
| **Institution** | UPES Dehradun — School of Computer Science |
| **Language** | C (C17 / C11 compatible) |
| **Course** | CSEG3053 — Design and Analysis of Algorithms |

---

## Table of Contents

1. [Overview](#overview)
2. [Features](#features)
3. [Algorithms Implemented](#algorithms-implemented)
4. [Project Structure](#project-structure)
5. [Getting Started](#getting-started)
6. [Usage](#usage)
7. [Menu Reference](#menu-reference)
8. [Data Files](#data-files)
9. [Verification & Testing](#verification--testing)
10. [Complexity Summary](#complexity-summary)
11. [Design Decisions](#design-decisions)
12. [Acknowledgements](#acknowledgements)

---

## Overview

Academic libraries hold large catalogs spread across several branches. Students need to:

- **find** relevant books quickly,
- **choose** the best books to read within a limited study time, and
- **move** books efficiently between campus branches.

This project solves all three with a single C program. Each feature is deliberately built on a classic algorithmic paradigm, so the system doubles as a working demonstration of **Divide & Conquer, Greedy, Dynamic Programming, String Matching, and Graph Algorithms**, with side-by-side comparisons and built-in instrumentation.

## Features

- **Keyword search** across title, author, genre and description using four string-matching algorithms
- **Exact title lookup** using iterative and recursive binary search
- **Catalog sorting** by title or rating using Merge Sort and Quick Sort
- **Reading-plan optimizer** using 0/1 Knapsack (DP) compared against a greedy heuristic
- **Book recommendations** using a deterministic, explainable nearest-neighbor metric (no ML)
- **Inter-branch routing** using Dijkstra and Bellman–Ford
- **Demonstration scenarios**: normal operation, constraint shock, and a 10,000-book stress test
- **Empirical benchmark suite** for routing algorithms at varying graph sizes
- **DAA Algorithm Workbench** with 20 standalone syllabus demos
- **CSV and JSON export** of the catalog
- **Automated verification suite** with 12 invariants run over 10 loops

## Algorithms Implemented

| Area | Algorithm(s) | Paradigm |
|---|---|---|
| Sorting | Merge Sort, Quick Sort | Divide & Conquer |
| Exact search | Binary Search (iterative and recursive) | Divide & Conquer |
| Keyword search | Naive, KMP, Rabin–Karp, Finite Automaton | String Matching |
| Reading plan | 0/1 Knapsack (DP) vs. value/weight greedy | Dynamic Programming / Greedy |
| Recommendation | Weighted nearest-neighbor ranking (top-k) | Deterministic similarity |
| Routing | Dijkstra, Bellman–Ford | Greedy / Dynamic Programming |
| Workbench | Max Subarray, Fast Power, Celebrity Problem, Strassen, Activity Selection, Interval Partitioning, Huffman, Prim, Kruskal, Matrix Chain, LCS, Optimal BST, Floyd–Warshall, Held–Karp TSP, N-Queens, Sum of Subsets, Backtracking Knapsack, TSP Branch & Bound, Ford–Fulkerson, Bipartite Matching, Chinese Remainder Theorem | Mixed |

## Project Structure

```
Phase_II/
├── src/
│   ├── main.c          # Entry point, menu control, scenarios, benchmarks, verification
│   ├── catalog.c/.h    # CSV loading, Merge/Quick Sort, binary search
│   ├── search.c/.h     # Naive, KMP, Rabin–Karp, Finite Automaton matchers
│   ├── recommend.c/.h  # Metadata nearest-neighbor recommender
│   ├── routing.c/.h    # Dijkstra and Bellman–Ford on the campus network
│   └── workbench.c/.h  # Standalone DAA syllabus demos
├── data/
│   ├── books_catalog.csv           # 40-book catalog
│   ├── campus_network_normal.txt   # 10 branches, 22 links
│   ├── campus_network_shock.txt    # Disrupted network for detour scenario
│   └── sample_recommendation_export.{csv,json}
├── Makefile
└── README.md
```

**Core data structures:** `Book`, `BookCatalog`, `CampusNetwork`, `SearchResult`, `RouteResult`, `ReadingPlanResult`, `RecommendationResult`.

## Getting Started

### Prerequisites

- A C compiler (GCC recommended). Check with `gcc --version`.
- `make` (optional; a plain `gcc` command is provided below).

| Platform | Installing GCC |
|---|---|
| Windows | MinGW-w64 or MSYS2, or use WSL |
| Ubuntu / WSL | `sudo apt install build-essential` |
| macOS | `xcode-select --install` |

### Build

From the `Phase_II` directory:

```bash
make
```

Or compile manually:

```bash
gcc -std=c17 -Wall -Wextra -O2 \
    src/main.c src/catalog.c src/recommend.c src/search.c src/routing.c src/workbench.c \
    -o digital_library_system
```

> **Older compilers:** if GCC reports `unrecognized command line option '-std=c17'`, use `-std=c11` instead.

> **Important:** the program reads `data/...` using relative paths, so always run it from the `Phase_II` directory.

### Run

```bash
./digital_library_system          # Linux / macOS / WSL / Git Bash
.\digital_library_system.exe      # Windows PowerShell
```

## Usage

### Interactive mode

Launch the program with no arguments to open the main menu, then enter a number from 1 to 12.

### Command-line flags

| Command | Description |
|---|---|
| `./digital_library_system --test 10` | Run the verification suite for 10 loops |
| `./digital_library_system --benchmark` | Run the Dijkstra vs. Bellman–Ford benchmark |
| `./digital_library_system --demo` | Run all three demonstration scenarios |
| `./digital_library_system --export` | Write the CSV and JSON reports |
| `./digital_library_system --workbench` | Open the DAA workbench menu |

### Suggested demo flow (about 2 minutes)

1. **Option 1**: keyword search (try `algorithm` or `graph`)
2. **Option 4**: reading plan (try a budget of `480`)
3. **Option 6** or **5**: shortest route or recommendations
4. **Option 11**: verification report

## Menu Reference

| # | Option | Algorithm(s) |
|---|---|---|
| 1 | Keyword & Abstract Search | Naive, KMP, Rabin–Karp, Finite Automaton |
| 2 | Exact Book Title Lookup | Iterative and recursive Binary Search |
| 3 | Catalog Sorting Engine | Merge Sort, Quick Sort |
| 4 | Reading Plan Optimizer | 0/1 Knapsack DP vs. Greedy ratio |
| 5 | Metadata Recommendations | Nearest-neighbor distance metric |
| 6 | Inter-Branch Book Transit | Dijkstra vs. Bellman–Ford |
| 7 | Demonstration Scenarios | Normal, Shock, 10,000-book stress test |
| 8 | Empirical Benchmark Suite | Routing at V = 10, 20, 30 |
| 9 | DAA Algorithm Workbench | 20 syllabus demos |
| 10 | Export Analytics Reports | CSV and JSON output |
| 11 | Automated Verification | 12-invariant oracle suite |
| 12 | Exit | — |

## Data Files

**`books_catalog.csv`** has the columns `id, title, rating, minutes, author, genre, year, description`.

**`campus_network_*.txt`** use this format:

```
<num_nodes> <num_edges>
<node_id> <branch name>        # one line per node
<u> <v> <travel_minutes>       # one line per edge
```

## Verification & Testing

The verification suite (menu option 11, or `--test N`) runs these 12 invariants per loop:

1. Merge Sort orders titles correctly
2. Quick Sort agrees with Merge Sort
3. Iterative binary search finds an existing title
4. Recursive binary search agrees with iterative
5. Binary search returns −1 for a missing title
6. Naive and KMP agree on match counts
7. Rabin–Karp agrees with KMP
8. Finite Automaton agrees with KMP
9. Knapsack plan never exceeds the time budget
10. Dijkstra finds a reachable optimal path
11. Bellman–Ford agrees with Dijkstra
12. Divide-and-conquer fast power is correct (2¹⁰ = 1024)

Expected result: `10/10 LOOPS PASSED`.

## Complexity Summary

| Algorithm | Time | Space / Notes |
|---|---|---|
| Merge Sort | O(n log n) | O(n) auxiliary; stable |
| Quick Sort | O(n log n) avg, O(n²) worst | In-place |
| Binary Search | O(log n) | Requires sorted input |
| Naive matching | O(n·m) | Baseline |
| KMP | O(n + m) | LPS prefix table |
| Rabin–Karp | O(n + m) avg | Rolling hash; collisions verified |
| Finite Automaton | O(n) scan | Costly transition-table build |
| 0/1 Knapsack (DP) | O(nW) | Exact optimum, with backtracking |
| Greedy (ratio) | O(n log n) | Approximate; can be suboptimal |
| Dijkstra (matrix) | O(V²) | Non-negative weights only |
| Bellman–Ford | O(V·E) | Handles negative weights; detects negative cycles |

## Design Decisions

- **Modular layout:** headers declare interfaces and `.c` files implement them, so any algorithm can be swapped and its behavior compared.
- **Non-ML recommender:** a weighted distance (genre mismatch +40, year difference ×1.5, rating difference ×10) is deterministic, explainable and easy to debug.
- **Side-by-side comparisons:** most menu options run two or more algorithms on the same input and report operation counts, so theory can be checked against practice.
- **Self-verifying:** the built-in invariant suite cross-checks algorithms against each other.

## Acknowledgements

Developed as a project for **CSEG3053 — Design and Analysis of Algorithms**, School of Computer Science, UPES Dehradun.
