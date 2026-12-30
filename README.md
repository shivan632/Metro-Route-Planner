<p align="center">
  <img src="output/MRP_logo.png" alt="Metro Route Planner Logo" width="180" />
</p>

# Metro Route Planner Using Graphs and Priority Queues in C

Menu-driven C11 console application for **Data Structures Using C Lab** (Online MCA, January 2027).

## Features
- **Startup & Exit Persistence**: Loads stations and weighted bidirectional tracks from [metro_network.txt](file:///c:/Users/shiva/Desktop/Shivan/JIIT/C_Lang/data/metro_network.txt) and safely saves updates back to disk.
- **Self-Implemented Data Structures (No External Libraries)**:
  - Weighted Graph with Adjacency Lists (linked lists) & dynamic station capacity
  - Hash Table with Separate Chaining (case-insensitive djb2 + dynamic rehashing)
  - Min-Heap Priority Queue (dynamic array)
  - Linked-List Queue & Linked-List Stack
- **Route Planning & Graph Analysis**:
  - Shortest route by distance via **Dijkstra's Algorithm** (Min-Heap + Stack path reconstruction)
  - Route with fewest stations via **Breadth-First Search (BFS)** (Queue + Stack path reconstruction)
  - Full network reachability check via **Depth-First Search (DFS)**
- **Runtime Editing**: Add stations, add connections, and close (remove) connections dynamically with full memory cleanup on exit.

## Project Structure
- `00_PLANNING/` — Project overview, requirements checklist, goals, scope, and risks
- `01_LOGIC/` — Data structures, algorithms, file format grammar, and memory ownership model
- `02_FLOW/` — Main control flow, module call order, user menu spec, and state diagram
- `03_TASKS/` — Task breakdown, build order, 18-station test plan, and submission checklist
- `04_SECURITY/` — Input validation, safe memory rules, error handling, and atomic file safety
- `05_AGENT_CONTEXT/` — Coding rules, style conventions, glossary, and decision log
- `src/` — C source and header files (ready for implementation following `03_TASKS/BUILD_ORDER.md`)
- `data/` — 18-station metro dataset (`metro_network.txt`)
- `docs/` — Final project report destination (`report.pdf`)

## Build & Run
```sh
make
make run
```
Or compile directly once `src/` files are implemented:
```sh
gcc -std=c11 -Wall -Wextra -pedantic src/*.c -o metro_planner
./metro_planner data/metro_network.txt
```
