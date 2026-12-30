# Context & Decision Log

Running record of architectural and design decisions made during planning.

| Date | Decision | Rationale |
|------|----------|-----------|
| 2026-12-10 | **Undirected (bidirectional) weighted edges** | Real metro tracks allow travel in both directions between adjacent stations. Stored as symmetric `u->v` and `v->u` `AdjNode` entries; written once (`u < v`) on save. |
| 2026-12-10 | **Store both `distance_km` (`double`) and `travel_time_min` (`int`) on every edge** | Lab prompt specifies *"distance/travel time between them"* and *"shortest route by distance"*. Optimizing Dijkstra by distance while displaying cumulative distance and travel time satisfies both seamlessly. |
| 2026-12-10 | **Pipe-delimited (`\|`) format for `data/metro_network.txt`** | Station names naturally contain spaces (`Rajiv Chowk`, `Hauz Khas`); `\|` avoids CSV quoting complexity while keeping file human-readable. |
| 2026-12-10 | **Station ID indirection (`HashTable` -> `int id` -> `Graph->stations[id]`)** | Allows `Graph->stations` to grow via `realloc` without invalidating pointers stored in `HashTable`, `MinHeap`, `Queue`, `Stack`, or `AdjNode`. |
| 2026-12-10 | **Case-insensitive djb2 HashTable with dynamic rehashing (> 0.75 load)** | Improves user UX (`rajiv chowk` matches `Rajiv Chowk`) and avoids any fixed bucket limit regardless of station count. |
| 2026-12-10 | **Lazy deletion in Min-Heap for Dijkstra** | Simpler, less error-prone, and standard for adjacency-list Dijkstra in $O((V + E) \log V)$ without maintaining a secondary position map inside the heap. |
| 2026-12-10 | **Strict ISO C11 with `fgets` + `strtol`/`strtod` (no `scanf`, no `strdup`)** | Eliminates newline/buffer bugs with multi-word station names and guarantees clean compilation on both Windows MinGW and Linux GCC. |
| 2026-12-10 | **18-station baseline dataset with intentional Dijkstra vs BFS divergence** | Exceeds the 15-station minimum (`>= 15`) and provides clear demonstration pairs (e.g., `Central Secretariat` <-> `Lajpat Nagar`) for tests, report screenshots, and viva. |
