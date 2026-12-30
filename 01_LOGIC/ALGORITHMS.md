# Algorithms Specification

## 1. Case-Insensitive String Hashing (djb2)
1. Start with `unsigned long hash = 5381`.
2. For each character `c` in `station_name`:
   - Convert to lowercase using `tolower((unsigned char)c)`.
   - Update `hash = ((hash << 5) + hash) + lc` (`hash * 33 + lc`).
3. Compute bucket index `hash % table->bucket_count`.
4. Walk the linked list at `buckets[idx]` comparing keys case-insensitively.
- **Time Complexity**: $O(L)$ where $L$ is station name length (~$O(1)$ average lookup).

---

## 2. Shortest Route by Distance — Dijkstra's Algorithm
- **Goal**: Find the path from `src_id` to `dest_id` minimizing total `distance_km` (also tracks cumulative `travel_time_min`).
- **Steps**:
  1. Allocate `dist[V]` initialized to `DBL_MAX`, `time_acc[V]` to `0`, `parent[V]` to `-1`, and `visited[V]` to `0`.
  2. Set `dist[src_id] = 0.0` and push `(src_id, 0.0)` into `MinHeap`.
  3. While `MinHeap` is not empty:
     - Pop `(u, d)` with minimum `d`.
     - If `visited[u]` is `1` (or `d > dist[u]`), skip (lazy deletion of stale heap entry).
     - Mark `visited[u] = 1`.
     - If `u == dest_id`, stop early—optimal shortest distance to `dest_id` is finalized.
     - For each neighbor `edge` (`v = edge->dest_id`) in `graph->stations[u].head`:
       - If `!visited[v]` and `dist[u] + edge->distance_km < dist[v]`:
         - Update `dist[v] = dist[u] + edge->distance_km`
         - Update `time_acc[v] = time_acc[u] + edge->travel_time_min`
         - Set `parent[v] = u`
         - Push `(v, dist[v])` into `MinHeap`.
  4. If `parent[dest_id] == -1 && src_id != dest_id`, report `"No route found"`.
  5. Otherwise, reconstruct the path using `Stack` (walk `curr = dest_id` via `parent[curr]` until `-1`, pushing each ID, then pop to print forward).
- **Time Complexity**: $O((V + E) \log V)$
- **Space Complexity**: $O(V + E)$

---

## 3. Fewest-Stations Route — Breadth-First Search (BFS)
- **Goal**: Find a path from `src_id` to `dest_id` minimizing the number of edges (station hops).
- **Steps**:
  1. Allocate `visited[V]` (`0`), `parent[V]` (`-1`), `hops[V]` (`0`), `dist_acc[V]` (`0.0`), `time_acc[V]` (`0`).
  2. Mark `visited[src_id] = 1` and `queue_enqueue(q, src_id)`.
  3. While `Queue` is not empty:
     - Dequeue `u`.
     - If `u == dest_id`, break early.
     - For each neighbor `edge` (`v = edge->dest_id`) in `graph->stations[u].head`:
       - If `!visited[v]`:
         - Mark `visited[v] = 1`
         - Set `parent[v] = u`, `hops[v] = hops[u] + 1`
         - Accumulate `dist_acc[v] = dist_acc[u] + edge->distance_km`, `time_acc[v] = time_acc[u] + edge->travel_time_min`
         - `queue_enqueue(q, v)`.
  4. If `!visited[dest_id]`, report `"No route found"`.
  5. Otherwise, push `dest_id -> ... -> src_id` onto `Stack` and pop to print the route, total stops, distance, and travel time.
- **Time Complexity**: $O(V + E)$
- **Space Complexity**: $O(V)$

---

## 4. Path Reconstruction via Stack
- **Goal**: Reverse the `parent[]` trace from destination back to source into natural travel order.
- **Steps**:
  1. Initialize empty `Stack`.
  2. Set `curr = dest_id`. Loop while `curr != -1`: `stack_push(s, curr)`, `curr = parent[curr]`.
  3. Pop IDs from `Stack` one by one and print `graph->stations[id].name`, inserting `" -> "` between stations.
- **Time Complexity**: $O(V)$ (bounded by path length $\le V$).
- **Space Complexity**: $O(V)$.

---

## 5. Network Reachability Check — Depth-First Search (DFS)
- **Goal**: Determine whether every station in the graph is reachable from a given `start_id`.
- **Steps**:
  1. Allocate `visited[V]` initialized to `0`, and `reachable_count = 0`.
  2. Create a `Stack`, push `start_id`, mark `visited[start_id] = 1`, `reachable_count = 1`.
  3. While `Stack` is not empty:
     - Pop `u`.
     - For each neighbor `edge` (`v = edge->dest_id`):
       - If `!visited[v]`:
         - Mark `visited[v] = 1`, `reachable_count++`
         - Push `v` onto `Stack`.
  4. Compare `reachable_count` with `graph->count`:
     - If equal: print `"All <V> stations are reachable from <start_name>."`
     - Else: print `"Only <reachable_count> of <V> stations are reachable"` and list every station where `visited[i] == 0`.
- **Time Complexity**: $O(V + E)$
- **Space Complexity**: $O(V)$
