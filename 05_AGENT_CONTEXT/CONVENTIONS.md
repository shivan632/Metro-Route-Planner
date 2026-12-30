# Coding Conventions

## 1. File & Header Structure
- Header files (`.h`) use uppercase include guards matching the filename:
  ```c
  #ifndef METRO_GRAPH_H
  #define METRO_GRAPH_H
  ...
  #endif /* METRO_GRAPH_H */
  ```
- Each `.c` file includes its own `.h` first, followed by project headers, then `<...>` standard headers.
- Keep headers minimal: forward-declare or expose only public types and function prototypes.

## 2. Naming Conventions
- **Types (`struct` / `typedef`)**: `PascalCase` (e.g., `Graph`, `Station`, `AdjNode`, `HashTable`, `MinHeap`, `Queue`, `Stack`).
- **Functions**: `snake_case` prefixed by module name:
  - `graph_*` (`graph_create`, `graph_add_station`, `graph_destroy`)
  - `ht_*` (`ht_create`, `ht_insert`, `ht_find`, `ht_destroy`)
  - `heap_*` (`heap_create`, `heap_push`, `heap_pop`, `heap_destroy`)
  - `queue_*` (`queue_create`, `queue_enqueue`, `queue_dequeue`, `queue_destroy`)
  - `stack_*` (`stack_create`, `stack_push`, `stack_pop`, `stack_destroy`)
  - `algo_*` (`algo_dijkstra_route`, `algo_bfs_route`, `algo_dfs_reachability`)
  - `file_*` (`file_load_network`, `file_save_network`)
- **Variables & Parameters**: `snake_case` (e.g., `station_id`, `distance_km`, `travel_time_min`).
- **Constants / Macros**: `UPPER_SNAKE_CASE` (e.g., `DEFAULT_DATA_PATH`, `HASH_LOAD_FACTOR`).

## 3. Formatting & Style
- **Indentation**: 4 spaces (no tabs in source files).
- **Line Width**: <= 100 characters.
- **Braces**: K&R style for functions and control blocks (`if (...) { ... }`). Always use braces on multi-line blocks.
- **Comments**:
  - Brief file-level comment describing module purpose.
  - Concise doc-style comment above each public function in `.h` (purpose, parameters, return value, ownership).
  - Inline comments explain **why** (invariants, lazy deletion, rollback), not obvious syntax.
