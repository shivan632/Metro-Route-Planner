# Memory Ownership & Lifecycle Model

Every heap allocation has a single owner responsible for freeing it.

## 1. Allocation Inventory

| Owner | Struct / Field | Allocated With | Where Allocated | Freed By |
|-------|----------------|----------------|-----------------|----------|
| `Graph` | `Graph *g` | `malloc` | `graph_create()` | `graph_destroy(g)` |
| `Graph` | `g->stations` (`Station*`) | `malloc` / `realloc` | `graph_create()`, `graph_add_station()` | `graph_destroy(g)` |
| `Station` | `stations[i].name` (`char*`) | `malloc` (`strlen + 1`) | `graph_add_station()` | `graph_destroy(g)` |
| `Station` | `AdjNode *` chain | `malloc` | `graph_add_connection()` | `graph_remove_connection()` (single edge) / `graph_destroy(g)` (all) |
| `HashTable` | `HashTable *ht` | `malloc` | `ht_create()` | `ht_destroy(ht)` |
| `HashTable` | `ht->buckets` (`HashNode**`) | `calloc` | `ht_create()`, `ht_rehash()` | `ht_destroy(ht)` (old array freed in `ht_rehash()`) |
| `HashNode` | `node` + `node->key` (`char*`) | `malloc` | `ht_insert()` | `ht_destroy(ht)` |
| `MinHeap` | `MinHeap *h`, `h->data` | `malloc` / `realloc` | `heap_create()`, `heap_push()` | `heap_destroy(h)` |
| `Queue` | `Queue *q`, `QueueNode *` | `malloc` | `queue_create()`, `queue_enqueue()` | `queue_dequeue()` / `queue_destroy(q)` |
| `Stack` | `Stack *s`, `StackNode *` | `malloc` | `stack_create()`, `stack_push()` | `stack_pop()` / `stack_destroy(s)` |
| `Algorithms` | `dist[]`, `parent[]`, `visited[]`, `time_acc[]`, `hops[]` | `malloc` / `calloc` | `algo_shortest_path()`, `algo_fewest_stops()`, `algo_check_reachability()` | Freed before each algorithm function returns (even on early error paths) |
| `File I/O` | Line read buffer | Stack buffer (`char line[512]`) or dynamic `char*` | `file_load_network()` | Automatic (stack) or freed immediately after parsing |

## 2. Destruction Order at Program Exit
In `main.c` cleanup block (reached on normal exit AND fatal startup load failure):
1. `ht_destroy(ht)` — frees every `HashNode->key`, every `HashNode`, `buckets`, and `HashTable`.
2. `graph_destroy(g)` — for each station `0 .. count - 1`: frees `AdjNode` linked list, frees `stations[i].name`; then frees `stations` array and `Graph` struct.
3. Temporary structures (`MinHeap`, `Queue`, `Stack`, algorithm scratch arrays) are always created and destroyed inside their respective algorithm calls, so none remain live across menu iterations.

## 3. Invariant Rules
- **No cross-module pointer sharing**: `HashTable` stores `int station_id`, never `char*` pointing into `Graph->stations[i].name` and never `Station*`. Thus `Graph` and `HashTable` can be destroyed in either order safely!
- **NULL-safe destructors**: All `*_destroy(ptr)` functions immediately `return` if `ptr == NULL`.
