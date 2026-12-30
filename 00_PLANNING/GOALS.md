# Goals & Definition of "Done"

## 1. Technical Definition of Done
The software implementation is considered **done** when all of the following hold true:
1. **Clean Compilation**: Compiles with zero warnings and zero errors under `gcc -std=c11 -Wall -Wextra -pedantic`.
2. **All 5 Custom Data Structures Verified**: Graph (adjacency list), Hash Table (chaining), Min-Heap, Queue, and Stack are cleanly separated into modules and implemented from scratch without external libraries.
3. **Dynamic Scaling**: Adding stations beyond initial capacity (e.g., 18 -> 40+ stations) works seamlessly via dynamic reallocation without overflow or fixed array limits.
4. **Algorithmic Accuracy**:
   - Dijkstra returns the exact minimum-distance route and total distance + travel time.
   - BFS returns a valid route with the minimum number of station hops.
   - Path reconstruction prints `Start -> ... -> End` in exact forward order using the Stack.
   - DFS accurately detects full reachability vs. disconnected components (including after closing a bridge connection).
5. **Data Persistence**: Adding a station/connection or closing a connection, saving on exit, and restarting the program reflects the exact persisted state.
6. **Memory Hygiene**: Clean run under Valgrind / AddressSanitizer (or equivalent allocation tracking) with **0 leaks**, **0 invalid reads/writes**, and **0 double frees** across normal exit and error paths.

## 2. Examination Definition of Done
1. `data/metro_network.txt` contains 18 realistic stations where shortest-distance and fewest-stations routes demonstrably differ on test pairs.
2. All test cases in `03_TASKS/TEST_PLAN.md` pass and terminal output screenshots are captured.
3. `docs/report.pdf` is compiled with all 7 required sections and clear ASCII/vector diagrams.
4. Email + Google Form are submitted before **1 January 2027**, and viva explanations are rehearsed.
