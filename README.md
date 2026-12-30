<div align="center">

<img src="output/MRP_logo.png" alt="Metro Route Planner Logo" width="160" />

# Metro Route Planner Using Graphs & Priority Queues in C

**A modular, menu-driven ISO C11 transit route planner powered by self-implemented graphs, chained hash tables, binary min-heaps, queues, and stacks.**

[![Standard: ISO C11](https://img.shields.io/badge/Standard-ISO%20C11-00599C?style=for-the-badge&logo=c&logoColor=white)](src/main.c)
[![External Libs: Zero](https://img.shields.io/badge/Dependencies-Zero%20External-0f766e?style=for-the-badge)](#data-structures--complexity)
[![Tests: 13/13 Passing](https://img.shields.io/badge/Tests-13%2F13%20Passing-15803d?style=for-the-badge)](#verification--memory-audit)
[![Memory Leaks: 0 Bytes](https://img.shields.io/badge/Memory%20Leaks-0%20Bytes%20(1769%2F1769)-16a34a?style=for-the-badge)](#verification--memory-audit)
[![Network: 18 Stations](https://img.shields.io/badge/Test%20Network-18%20Stations%20%7C%2023%20Tracks-b45309?style=for-the-badge)](data/metro_network.txt)

[Features](#key-features) • [Architecture](#architecture--module-layering) • [Data Structures](#data-structures--complexity) • [Quick Start](#build--run) • [Screenshots](#output-screenshots) • [Verification](#verification--memory-audit)

</div>

---

## Overview

**Metro Route Planner** models an urban rail network as an **undirected weighted graph** loaded from [`data/metro_network.txt`](data/metro_network.txt) at startup. Every data structure—linked-list stack, linked-list queue, dynamic binary min-heap, separate-chaining hash table, and adjacency-list graph—is built **from scratch in pure C11** using dynamic memory allocation (`malloc` / `calloc` / `realloc` / `free`) with zero fixed station limits and zero external libraries.

> **Why Two Routing Algorithms?**  
> On the included 18-station Delhi-inspired metro graph, querying **`Central Secretariat` → `Lajpat Nagar`** clearly shows how the two planners complement each other:
> - **BFS (Fewest Stations):** Chooses the direct 1-hop bypass (`Central Secretariat -> Lajpat Nagar`, **1 stop**, **6.20 km**, 10 min).
> - **Dijkstra (Shortest Distance):** Discovers the shorter 2-hop corridor via `INA` (`Central Secretariat -> INA -> Lajpat Nagar`, **2 hops**, **3.90 km**, 8 min).

---

## Key Features

- **Shortest Route by Distance (Dijkstra's Algorithm):** Uses a custom dynamically resizing **Binary Min-Heap** priority queue with lazy deletion to minimize total distance (`km`) and report stops, distance, and travel time (`min`).
- **Fewest-Stations Route (BFS):** Uses a custom **Linked-List FIFO Queue** to guarantee the minimum number of station hops while accumulating distance and travel time.
- **Station-by-Station Path Reconstruction (Stack):** Walks parent pointers backward and reverses them through a custom **Linked-List LIFO Stack** for forward route display (`Source -> ... -> Destination`).
- **Network Reachability Audit (DFS):** Uses an iterative **Stack-based DFS** to verify whether all stations are reachable from any starting hub and explicitly lists isolated stations after track closures.
- **Fast Case-Insensitive Station Lookup:** Indexes station names in a **Separate-Chaining Hash Table** (`djb2` hash, auto-rehashes above `0.75` load factor) so queries like `central secretariat` resolve cleanly.
- **Live Network Editing & Atomic Persistence:** Add stations, add bidirectional connections, or close tracks at runtime; saves via a temporary `.tmp` (and `.bak` swap on Windows) in [`file_io.c`](src/file_io.c) so existing network files are never corrupted on write failure.
- **Strict Memory & Input Safety:** Dynamically sized stdin/file line readers handle arbitrarily long lines, validate all weights and pipe (`|`) inputs, and free 100% of allocated memory on exit or error.

---

## Architecture & Module Layering

Dependencies strictly flow downward so leaf containers remain reusable and independent:

```mermaid
flowchart TD
    M["main.c<br/>(Interactive Menu & Input Validation)"] --> A["algorithms.c / .h<br/>(Dijkstra, BFS, DFS, Path Stack)"]
    M --> F["file_io.c / .h<br/>(Parser & Atomic Save)"]
    M --> G["graph.c / .h<br/>(Station Array & Symmetric AdjLists)"]
    M --> H["hash_table.c / .h<br/>(djb2 Chaining + Rehash)"]
    F --> G
    F --> H
    A --> G
    A --> MH["min_heap.c / .h<br/>(Dynamic Priority Queue)"]
    A --> Q["queue.c / .h<br/>(FIFO Linked Queue)"]
    A --> S["stack.c / .h<br/>(LIFO Linked Stack)"]
    G --> H
```

---

## Data Structures & Complexity

| Component | Implementation | Key Operations & Complexity | Source |
| :--- | :--- | :--- | :--- |
| **Weighted Graph** | `realloc`-backed `Station[]` array (init cap 16) + symmetric `AdjNode` linked lists | Add station *O(1)* amort.; add/remove edge *O(deg(u) + deg(v))* | [`src/graph.h`](src/graph.h), [`src/graph.c`](src/graph.c) |
| **Hash Table** | Separate chaining + case-insensitive `djb2` + auto-rehash at load > `0.75` (init 31 buckets) | Insert / find *O(L)* avg (~*O(1)* for name length *L*) | [`src/hash_table.h`](src/hash_table.h), [`src/hash_table.c`](src/hash_table.c) |
| **Min-Heap Priority Queue** | Dynamic array of `HeapItem(station_id, distance)` (init cap 16, 2× growth) | `heap_push` / `heap_pop` *O(log N)* | [`src/min_heap.h`](src/min_heap.h), [`src/min_heap.c`](src/min_heap.c) |
| **FIFO Queue** | Singly linked list with `front` and `rear` pointers | `queue_enqueue` / `queue_dequeue` *O(1)* | [`src/queue.h`](src/queue.h), [`src/queue.c`](src/queue.c) |
| **LIFO Stack** | Singly linked list with `top` pointer | `stack_push` / `stack_pop` / `stack_peek` *O(1)* | [`src/stack.h`](src/stack.h), [`src/stack.c`](src/stack.c) |

### Algorithmic Time & Space Complexity

| Algorithm | Structures Used | Time Complexity | Space Complexity |
| :--- | :--- | :--- | :--- |
| **Dijkstra Shortest Distance** | Graph + Min-Heap + Stack | *O((V + E) log V)* | *O(V + E)* |
| **BFS Fewest Stations** | Graph + Queue + Stack | *O(V + E)* | *O(V)* |
| **DFS Reachability Check** | Graph + Stack | *O(V + E)* | *O(V)* |
| **Stack Path Reconstruction** | Stack | *O(V)* | *O(V)* |

---

## Build & Run

### Prerequisites
- `gcc` supporting `-std=c11` (GCC / MinGW-w64 on Windows, Clang/GCC on Linux & macOS)
- `make` or `mingw32-make` (optional; direct `gcc` command also works)

### Using Makefile
```sh
# Build optimized binary (-std=c11 -Wall -Wextra -pedantic -Werror -O2)
make

# Build and launch with the 18-station default dataset
make run

# Build debug binary with AddressSanitizer + UndefinedBehaviorSanitizer
make debug

# Clean build artifacts
make clean
```

> **Windows (MinGW):** Use `mingw32-make` and run `.\metro_planner.exe data\metro_network.txt`.

### Direct Compilation (Without Make)
```sh
gcc -std=c11 -Wall -Wextra -pedantic -Werror -O2 src/*.c -o metro_planner
./metro_planner data/metro_network.txt
```

---

## Interactive Menu & Sample Session

```text
Loaded 18 stations and 23 connections from 'data/metro_network.txt'.

==================================================
  METRO ROUTE PLANNER (Stations: 18 | Tracks: 23)
==================================================
1. Show all stations and connections
2. Find shortest route by distance (Dijkstra)
3. Find route with fewest stations (BFS)
4. Check reachability from a station (DFS)
5. Add new station
6. Add new connection
7. Remove (close) a connection
8. Save network to file
9. Save and Exit
--------------------------------------------------
Enter choice (1-9): 2
Enter source station     : Kashmere Gate
Enter destination station: Hauz Khas

[Shortest Route by Distance (Dijkstra)]
Route      : Kashmere Gate -> Mandi House -> Janpath -> Central Secretariat -> INA -> AIIMS -> Hauz Khas
Stops      : 6 connections (7 stations)
Distance   : 11.40 km
Travel Time: 23 min
```

### Data File Format ([`data/metro_network.txt`](data/metro_network.txt))

```text
STATIONS 18
S|Kashmere Gate
S|Chandni Chowk
...
CONNECTIONS 23
C|Kashmere Gate|Yamuna Bank|5.20|9
C|Kashmere Gate|Mandi House|3.60|7
...
```

---

## Output Screenshots

| Startup & Network Display (Option 1) | Dijkstra vs. BFS Route Comparison |
| :---: | :---: |
| ![Startup & Network Display](output/01_menu_and_network.png) | ![Dijkstra vs BFS Comparison](output/02_dijkstra_vs_bfs.png) |

| DFS Reachability & Track Closure | Runtime Add, Atomic Save & Memory Audit |
| :---: | :---: |
| ![DFS Reachability & Track Closure](output/03_dfs_and_close_edge.png) | ![Runtime Add Save & Memory Audit](output/04_add_save_and_memory.png) |

---

## Verification & Memory Audit

- **Compiler Cleanliness:** Compiled with zero warnings under `gcc -std=c11 -Wall -Wextra -pedantic -Werror -O2`.
- **Functional Test Suite ([`output/test_results.txt`](output/test_results.txt)):** **`13 / 13` test cases passed** (`TC01`–`TC13`), covering startup parsing, case-insensitive lookup, Dijkstra vs. BFS divergence, DFS reachability before/after track removal, dynamic resizing past initial capacity (`43` stations), persistence round-trips, invalid input guards, and missing-file startup handling.
- **Heap & Leak Audit ([`output/memory_audit.txt`](output/memory_audit.txt)):** Audited via linker-wrapped `malloc` / `calloc` / `realloc` / `free` across all leaf containers, 18-station workflows, a **120-station stress test**, and malformed-file cleanup: **`allocs = 1769`, `frees = 1769`, `leaks = 0` bytes**.

---

## Repository Structure

```text
Metro-Route-Planner/
├── 00_PLANNING/          # Project overview, requirements, goals, scope, and risks
├── 01_LOGIC/             # Data structures, algorithms, file grammar, memory model
├── 02_FLOW/              # Main flow, module interaction, menu spec, state diagram
├── 03_TASKS/             # Task breakdown, build order, test plan, submission checklist
├── 04_SECURITY/          # Input validation, safe memory rules, error & file safety
├── 05_AGENT_CONTEXT/     # Agent rules, coding conventions, glossary, decision log
├── data/
│   └── metro_network.txt # 18-station, 23-track test metro network
├── docs/
│   └── report.pdf        # Complete project report (40 pages, diagrams & outputs)
├── output/               # Console screenshots, logo, demo & audit logs
├── src/                  # Pure ISO C11 implementation (15 .h/.c files)
├── Makefile              # Cross-platform build, debug & run targets
├── .gitignore            # Excludes compiled objects, binaries, and temp files
└── README.md             # Project documentation
```

---

## Documentation & Author

- **Full Project Report:** [`docs/report.pdf`](docs/report.pdf)
- **Author:** Shivan Mishra — Online MCA (July 2026 / Semester 1), Jaypee Institute of Information Technology (JIIT CDOE), Noida
- **Course:** Data Structures Using C Lab (January 2027 Examination)
