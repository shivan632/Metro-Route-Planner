# Data Structures Specification

All 5 core data structures are self-implemented in pure C11 without external libraries.

---

## 1. Weighted Graph (Adjacency List) — `graph.h / graph.c`
- **Purpose**: Represents stations as vertices and metro tracks as undirected weighted edges.
- **Representation**:
  - `AdjNode`: singly linked list node storing `int dest_id`, `double distance_km`, `int travel_time_min`, `struct AdjNode *next`.
  - `Station`: `int id`, `char *name` (heap-allocated), `AdjNode *head`.
  - `Graph`: `Station *stations` (dynamically growing array via `realloc`), `size_t count`, `size_t capacity`.
- **Diagram**:
```text
Graph.stations (dynamic array, grows via realloc)
+-----+---------------+      +---------+-------+------+------+      +---------+-------+------+------+
| [0] | "Kashmere Gate| ---> | dest: 1 | 2.1km | 4min | next | ---> | dest: 4 | 3.4km | 6min | NULL |
+-----+---------------+      +---------+-------+------+------+      +---------+-------+------+------+
| [1] | "Chandni Chk" | ---> | dest: 0 | 2.1km | 4min | next | ---> ...
+-----+---------------+
| ... | ...           |
+-----+---------------+
```
- **Operations & Complexity** ($V$ = stations, $E$ = connections, $\deg(u)$ = degree of $u$):
  - `graph_add_station`: $O(1)$ amortized (doubles capacity when full)
  - `graph_add_connection(u, v, d, t)`: $O(\deg(u) + \deg(v))$ to check duplicate + $O(1)$ head insert for both directions
  - `graph_remove_connection(u, v)`: $O(\deg(u) + \deg(v))$ to unlink both `u->v` and `v->u`
  - `graph_has_connection(u, v)`: $O(\deg(u))$

---

## 2. Hash Table (Separate Chaining) — `hash_table.h / hash_table.c`
- **Purpose**: Maps `station_name` (case-insensitive) to integer `station_id` in $O(1)$ average time.
- **Representation**:
  - `HashNode`: `char *key` (lowercased station name), `int station_id`, `struct HashNode *next`.
  - `HashTable`: `HashNode **buckets` (array of bucket head pointers), `size_t bucket_count`, `size_t size`.
- **Hash Function**: Case-insensitive **djb2** (`hash = hash * 33 + tolower(c)`), modulo `bucket_count`.
- **Dynamic Resizing**: Rehashes into `bucket_count * 2 + 1` whenever load factor `size / bucket_count > 0.75`.
- **Diagram**:
```text
buckets[]
 [0] -> NULL
 [1] -> ["rajiv chowk" | id: 3] -> ["hauz khas" | id: 12] -> NULL
 [2] -> ["new delhi"   | id: 2] -> NULL
 ...
```
- **Operations & Complexity**:
  - `ht_insert(name, id)`: $O(1)$ average, $O(n)$ worst-case
  - `ht_find(name)`: $O(1)$ average, $O(n)$ worst-case
  - `ht_destroy()`: $O(V + B)$ where $B$ is `bucket_count`

---

## 3. Min-Heap Priority Queue — `min_heap.h / min_heap.c`
- **Purpose**: Efficiently extracts the unvisited station with the smallest tentative distance in Dijkstra's algorithm.
- **Representation**:
  - `HeapItem`: `int station_id`, `double distance`.
  - `MinHeap`: `HeapItem *data` (0-indexed dynamic array), `size_t size`, `size_t capacity`.
- **Heap Property**: For every index $i > 0$, `data[parent(i)].distance <= data[i].distance` where `parent(i) = (i - 1) / 2`, `left(i) = 2*i + 1`, `right(i) = 2*i + 2`.
- **Diagram**:
```text
         (id:2, 1.5km)
         /           \
  (id:5, 3.2km)   (id:7, 4.0km)
     /
(id:9, 6.1km)
```
- **Operations & Complexity**:
  - `heap_push(id, dist)`: $O(\log H)$ amortized (grows via `realloc` if `size == capacity`)
  - `heap_pop(&out)`: $O(\log H)$
  - `heap_is_empty()`: $O(1)$

---

## 4. Queue (Linked List FIFO) — `queue.h / queue.c`
- **Purpose**: Drives level-order traversal in Breadth-First Search (BFS) to find fewest-station routes.
- **Representation**:
  - `QueueNode`: `int station_id`, `struct QueueNode *next`.
  - `Queue`: `QueueNode *front`, `QueueNode *rear`, `size_t size`.
- **Diagram**:
```text
front -> [id: 0] -> [id: 1] -> [id: 4] -> NULL <- rear
```
- **Operations & Complexity**:
  - `queue_enqueue(id)`: $O(1)$
  - `queue_dequeue(&out)`: $O(1)$
  - `queue_is_empty()`: $O(1)$

---

## 5. Stack (Linked List LIFO) — `stack.h / stack.c`
- **Purpose**: Reconstructs routes from `parent[]` array (walking `dest -> ... -> src` and popping `src -> ... -> dest`), and supports iterative DFS traversal.
- **Representation**:
  - `StackNode`: `int station_id`, `struct StackNode *next`.
  - `Stack`: `StackNode *top`, `size_t size`.
- **Diagram**:
```text
top -> [id: 0 (src)] -> [id: 2] -> [id: 5 (dest)] -> NULL
```
- **Operations & Complexity**:
  - `stack_push(id)`: $O(1)$
  - `stack_pop(&out)`: $O(1)$
  - `stack_is_empty()`: $O(1)$
