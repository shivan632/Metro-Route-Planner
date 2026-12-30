# Project Glossary

| Term | Meaning in This Project |
|------|-------------------------|
| **Station (Vertex)** | A named metro stop assigned a unique sequential `int id` (`0..V-1`) in `Graph->stations` and indexed by name in `HashTable`. |
| **Connection (Edge)** | A bidirectional metro track segment linking two distinct stations with a positive `distance_km` (`double`) and `travel_time_min` (`int`). |
| **Adjacency List** | A singly linked list of `AdjNode` entries attached to each `Station`, representing all stations directly connected to it. |
| **Route / Path** | An ordered sequence of stations `S_0 -> S_1 -> ... -> S_k` connecting a source station to a destination station. |
| **Shortest Route (Distance)** | The route minimizing the sum of `distance_km` across all edges, computed via Dijkstra's algorithm + Min-Heap. |
| **Fewest-Stations Route** | The route minimizing the number of edges (`k`), computed via Breadth-First Search (BFS) + Queue. |
| **Path Reconstruction** | Walking backward through `parent[]` from destination to source and pushing IDs onto a Stack so popping prints the route forward. |
| **Reachability** | Whether a path exists from a chosen start station to every other station in the graph, verified using Depth-First Search (DFS). |
| **Closing a Connection** | Removing an edge between two stations from both adjacency lists (`u->v` and `v->u`) at runtime without deleting the stations themselves. |
| **Dirty State** | Boolean flag (`is_dirty`) indicating that in-memory edits have not yet been saved to `data/metro_network.txt`. |
| **Lazy Deletion (Heap)** | Allowing outdated `(station_id, old_dist)` entries to remain in the Min-Heap and skipping them when popped if `visited[id]` is already set. |
