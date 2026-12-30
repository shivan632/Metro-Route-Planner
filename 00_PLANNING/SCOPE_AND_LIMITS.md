# Scope, Boundaries, and Assumptions

## 1. In Scope
- Console-based, menu-driven C11 application (`stdin`/`stdout`).
- Undirected (bidirectional) weighted metro network: every connection between `A` and `B` permits travel `A <-> B` with symmetric `distance` (km) and `travel_time` (minutes).
- Dynamic station management: add station, add connection, close/remove connection, display network.
- Routing & analysis:
  - Shortest route by distance (Dijkstra + Min-Heap + Stack).
  - Fewest stations route (BFS + Queue + Stack).
  - Full network reachability check from a source station (DFS).
- Text-file persistence (`data/metro_network.txt`) loaded at startup and saved on exit (plus optional manual save).
- Case-insensitive station name lookup (while preserving display capitalization).

## 2. Out of Scope
- GUI / web / ncurses interface (strictly standard C terminal I/O).
- Multi-graph parallel edges between the same pair of stations (at most one direct connection per station pair; adding an existing connection is rejected or requires closing first).
- Directed/one-way metro tracks.
- Deleting a station node completely (the brief specifies: *"add a new station or connection, and to close (remove) a connection, at run time"*). Closing all connections of a station leaves it isolated, which neatly exercises DFS unreachability!
- Line-transfer penalty modeling or real-time train schedules.
- Concurrency, networking, or multi-user file locking.

## 3. Key Assumptions
1. **Unique Station Names**: Station names are unique (case-insensitively) and contain no `|` characters or control characters.
2. **Positive Weights**: Every connection has `distance > 0.0` (km) and `travel_time > 0` (minutes).
3. **Self-Loops Disallowed**: A station cannot connect to itself (`A == B`).
4. **Platform**: Standard C11 compiled with GCC/MinGW (Windows) or GCC/Clang (Linux/macOS) without POSIX-only or Win32-only dependencies in core logic.
5. **Character Encoding**: ASCII station names (up to reasonable practical length, dynamically allocated per string).
