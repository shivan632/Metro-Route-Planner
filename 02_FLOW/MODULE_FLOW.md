# Module Call Flow

Per-feature call sequences showing exact interactions between modules.

## 1. Startup Load
`main()`
  -> `graph_create(16)`
  -> `ht_create(31)`
  -> `file_load_network(path, g, ht)`
       -> `fgets` line by line
       -> `str_trim()`
       -> `graph_add_station(g, name)` -> returns `id`
       -> `ht_insert(ht, name, id)`
       -> `ht_find(ht, src)` & `ht_find(ht, dst)`
       -> `graph_add_connection(g, src_id, dst_id, dist, time)`

## 2. Shortest Route by Distance (Option 2)
`handle_shortest_route(g, ht)`
  -> `read_station_id(ht, "Enter source station: ", &src_id)`
  -> `read_station_id(ht, "Enter destination station: ", &dest_id)`
  -> `algo_dijkstra_route(g, src_id, dest_id)`
       -> `heap_create(g->count)`
       -> `heap_push(h, src_id, 0.0)`
       -> loop `heap_pop(h, &item)` & relax `g->stations[u].head`
       -> `algo_print_path_stack(g, parent, src_id, dest_id)`
            -> `stack_create()`
            -> `stack_push()` from `dest_id` back to `src_id`
            -> `stack_pop()` & `printf` forward route
            -> `stack_destroy(s)`
       -> `heap_destroy(h)`
       -> `free(dist)`, `free(time_acc)`, `free(parent)`, `free(visited)`

## 3. Fewest-Stations Route (Option 3)
`handle_fewest_stops(g, ht)`
  -> `read_station_id(ht, ...)` for `src_id` and `dest_id`
  -> `algo_bfs_route(g, src_id, dest_id)`
       -> `queue_create()`
       -> `queue_enqueue(q, src_id)`
       -> loop `queue_dequeue(q, &u)` & scan `g->stations[u].head`
       -> `algo_print_path_stack(g, parent, src_id, dest_id)`
       -> `queue_destroy(q)`
       -> `free(...)`

## 4. Network Reachability Check (Option 4)
`handle_reachability(g, ht)`
  -> `read_station_id(ht, "Enter starting station: ", &start_id)`
  -> `algo_dfs_reachability(g, start_id)`
       -> `stack_create()`
       -> `stack_push(s, start_id)`
       -> loop `stack_pop(s, &u)` & push unvisited neighbors
       -> report reachable count and any unreachable station names
       -> `stack_destroy(s)`
       -> `free(visited)`

## 5. Runtime Edits (Options 5, 6, 7)
- **Add Station**: `read_line()` -> validate non-empty & no `|` -> `ht_find(ht, name)` must not exist -> `graph_add_station(g, name)` -> `ht_insert(ht, name, id)` -> `is_dirty = true`.
- **Add Connection**: `read_station_id` x2 -> check `src_id != dest_id` -> check `!graph_has_connection` -> read positive `distance` and `travel_time` -> `graph_add_connection` -> `is_dirty = true`.
- **Close Connection**: `read_station_id` x2 -> `graph_remove_connection` -> if removed, `is_dirty = true`; else report connection did not exist.
