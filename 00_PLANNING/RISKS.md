# Risks and Mitigations

| ID | Risk | Impact | Likelihood | Mitigation |
|----|------|--------|------------|------------|
| R1 | **Memory leaks or double-free** across linked lists (adjacency lists, hash chains, stack, queue) | Crash or rubric deduction | High | Assign clear ownership in `01_LOGIC/MEMORY_MODEL.md`; run ASan/Valgrind checks; set pointers to `NULL` after `free`. |
| R2 | **Dangling pointers after dynamic `realloc`** of the stations array | Undefined behavior / segfault | Medium | Reference stations by stable integer `station_id` (`0..N-1`) in HashTable, MinHeap, Queue, Stack, and AdjNode—never store `Station*` pointers across `realloc`. |
| R3 | **Duplicate or stale entries in Min-Heap** during Dijkstra | Wrong shortest path or crash | Medium | Standard lazy-deletion pattern in Dijkstra: skip popped `(u, d)` if `d > dist[u]` or `visited[u]` is already true; bound heap capacity dynamically. |
| R4 | **Buffer issues or newline bugs with `scanf`** when station names have spaces (e.g., `Rajiv Chowk`) | Input skipping / truncated names | High | Never mix `scanf` with `fgets`. Use `fgets` exclusively for all user and file input, with helper functions to trim whitespace and parse numbers via `strtol`/`strtod`. |
| R5 | **Corrupted `data/metro_network.txt`** if write fails mid-save | Data loss on exit | Medium | Write to a temporary file (`metro_network.txt.tmp`), verify all `fprintf` writes and `fclose`, then atomically replace the target file. |
| R6 | **Asymmetric adjacency list corruption** when adding or closing a connection | Dijkstra/BFS/DFS disagree | Medium | Encapsulate `graph_add_connection` and `graph_remove_connection` so both `u->v` and `v->u` are updated together (with rollback if the second `malloc` fails). |
| R7 | **Disconnected graph edge cases** (isolated stations after closing a connection) | Infinite loop or `DBL_MAX` printed as distance | Medium | Explicitly check `visited[dest]` / `parent[dest] != -1` before reconstructing path; print clear `"No route exists"` message. |
| R8 | **Cross-platform compiler warnings/issues** (Windows MinGW vs Linux GCC) | Fails during live viva | Low | Stick strictly to ISO C11 standard library (`stdio.h`, `stdlib.h`, `string.h`, `ctype.h`, `float.h`, `limits.h`); avoid `strdup` (POSIX) and write custom `str_dup_safe`. |
