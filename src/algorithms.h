#ifndef METRO_ALGORITHMS_H
#define METRO_ALGORITHMS_H

#include "graph.h"

/* Finds and prints the shortest route by distance from src_id to dest_id
 * using Dijkstra's algorithm with a MinHeap and Stack path reconstruction. */
void algo_dijkstra_route(const Graph *graph, int src_id, int dest_id);

/* Finds and prints the route with the fewest stations from src_id to dest_id
 * using Breadth-First Search (BFS) with a Queue and Stack path reconstruction. */
void algo_bfs_route(const Graph *graph, int src_id, int dest_id);

/* Checks whether every station in graph is reachable from start_id
 * using Depth-First Search (DFS) and prints reachable/unreachable summary. */
void algo_dfs_reachability(const Graph *graph, int start_id);

#endif /* METRO_ALGORITHMS_H */
