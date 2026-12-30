# Task Breakdown

Each task is an independent, testable unit of work.

| Task ID | Module / Deliverable | Description | Verification Criteria |
|---------|----------------------|-------------|-----------------------|
| T1 | `src/input_utils.h/.c` | Safe `fgets` input reading, whitespace trimming, `str_dup_safe`, `str_casecmp_safe`, `parse_double`, `parse_int`. | Handles long lines, spaces, empty inputs, invalid numbers without buffer overflow. |
| T2 | `src/stack.h/.c` | Linked-list LIFO stack (`create`, `push`, `pop`, `is_empty`, `destroy`). | Push/pop preserves LIFO; `destroy` frees all remaining nodes; zero leaks. |
| T3 | `src/queue.h/.c` | Linked-list FIFO queue (`create`, `enqueue`, `dequeue`, `is_empty`, `destroy`). | Enqueue/dequeue preserves FIFO; `destroy` frees all remaining nodes; zero leaks. |
| T4 | `src/min_heap.h/.c` | Dynamic array Min-Heap (`create`, `push`, `pop`, `is_empty`, `destroy`). | Always pops smallest `distance`; resizes smoothly past initial capacity. |
| T5 | `src/hash_table.h/.c` | Separate-chaining hash table with case-insensitive djb2 and dynamic rehash. | Inserts 50+ keys, handles collisions, finds mixed-case names, frees all keys/nodes. |
| T6 | `src/graph.h/.c` | Dynamic station array + adjacency linked lists (`add_station`, `add_connection`, `remove_connection`, `has_connection`, `print`, `destroy`). | Bidirectional edges stay symmetric; duplicate/self-loop rejected; capacity doubles on growth. |
| T7 | `src/file_io.h/.c` | Load `data/metro_network.txt` into `Graph` + `HashTable`; atomic write to `.tmp` and rename on save. | Round-trip load -> save -> load preserves all stations, weights, and counts. |
| T8 | `src/algorithms.h/.c` | Dijkstra (Min-Heap + Stack), BFS (Queue + Stack), DFS Reachability (Stack). | Shortest path, fewest stops, and disconnected detection verified on 18-station graph. |
| T9 | `src/main.c` | Menu UI, startup load, input prompts, dirty-state tracking, exit cleanup. | All options 0-9 work cleanly; no leaks on exit or malformed input. |
| T10 | Testing & Sanitizers | Run all cases in `TEST_PLAN.md` under `-fsanitize=address,undefined` (or Valgrind). | 100% pass rate, zero compiler warnings, zero memory leaks. |
| T11 | `docs/report.pdf` | Compile project report with diagrams, complexity, source code, and screenshots. | Includes all 7 mandatory sections from exam email. |
