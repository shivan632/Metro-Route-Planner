# Build & Implementation Order

Write and unit-test modules bottom-up so every layer builds only on verified dependencies.

```text
Layer 1 (Utilities & Standalone Data Structures — no internal dependencies)
  1. src/input_utils.h  + src/input_utils.c
  2. src/stack.h        + src/stack.c
  3. src/queue.h        + src/queue.c
  4. src/min_heap.h     + src/min_heap.c
  5. src/hash_table.h   + src/hash_table.c    (uses input_utils for case-insensitive helpers)

Layer 2 (Core Graph Model)
  6. src/graph.h        + src/graph.c         (uses input_utils)

Layer 3 (Persistence & Graph Algorithms)
  7. src/file_io.h      + src/file_io.c       (uses graph, hash_table, input_utils)
  8. src/algorithms.h   + src/algorithms.c    (uses graph, min_heap, queue, stack)

Layer 4 (Application Entry Point)
  9. src/main.c                               (integrates all modules)
```

## Incremental Compilation Milestones
1. After Layer 1: compile standalone objects with `gcc -std=c11 -Wall -Wextra -pedantic -c`.
2. After Layer 2–3: verify `file_load_network` + `graph_print` + algorithms with a temporary test harness or CLI.
3. After Layer 4: full `make` build + ASan/Valgrind test run across `TEST_PLAN.md`.
