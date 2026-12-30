#ifndef METRO_GRAPH_H
#define METRO_GRAPH_H

#include <stdbool.h>
#include <stddef.h>

#include "hash_table.h"

/* Linked-list adjacency node representing a directed half of a bidirectional track. */
typedef struct AdjNode {
    int dest_id;
    double distance_km;
    int travel_time_min;
    struct AdjNode *next;
} AdjNode;

/* Metro station vertex stored in the graph's dynamically resizing array. */
typedef struct Station {
    int id;
    char *name;
    AdjNode *head;
} Station;

/* Undirected weighted graph represented via dynamic station array and adjacency lists. */
typedef struct Graph {
    Station *stations;
    size_t count;
    size_t capacity;
    size_t edge_count;
} Graph;

/* Creates an empty graph with initial_capacity (defaults if 0). Returns NULL on OOM. */
Graph *graph_create(size_t initial_capacity);

/* Adds a new station with a heap-copied name, resizing stations array dynamically.
 * Returns the assigned station_id (>= 0), or -1 on invalid input or OOM. */
int graph_add_station(Graph *graph, const char *name);

/* Convenience lookup using HashTable; validates station_id bounds within graph. */
int graph_lookup_station(const Graph *graph, const HashTable *ht, const char *name);

/* Returns true if an edge currently exists between u_id and v_id. */
bool graph_has_connection(const Graph *graph, int u_id, int v_id);

/* Adds an undirected weighted connection between u_id and v_id (both directions).
 * Rejects invalid IDs, self-loops, non-positive weights, and duplicate connections. */
bool graph_add_connection(Graph *graph,
                          int u_id,
                          int v_id,
                          double distance_km,
                          int travel_time_min);

/* Removes the undirected connection between u_id and v_id (both directions).
 * Returns true if the connection existed and was removed, false otherwise. */
bool graph_remove_connection(Graph *graph, int u_id, int v_id);

/* Returns the station name for station_id, or NULL if invalid. */
const char *graph_station_name(const Graph *graph, int station_id);

/* Returns the number of stations currently in the graph. */
size_t graph_station_count(const Graph *graph);

/* Returns the number of unique undirected connections in the graph. */
size_t graph_edge_count(const Graph *graph);

/* Prints all stations and their direct connections to stdout. */
void graph_print(const Graph *graph);

/* Frees all adjacency lists, station names, stations array, and Graph struct (NULL-safe). */
void graph_destroy(Graph *graph);

#endif /* METRO_GRAPH_H */
