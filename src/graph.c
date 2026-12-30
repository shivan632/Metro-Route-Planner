#include "graph.h"

#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRAPH_DEFAULT_CAPACITY 16U

static bool is_valid_id(const Graph *graph, int station_id) {
    return graph && station_id >= 0 && (size_t)station_id < graph->count;
}

static char *dup_string(const char *src) {
    size_t len = strlen(src);
    char *copy = malloc(len + 1);
    if (!copy) {
        return NULL;
    }
    memcpy(copy, src, len + 1);
    return copy;
}

static bool graph_ensure_capacity(Graph *graph) {
    if (graph->count < graph->capacity) {
        return true;
    }
    if (graph->capacity > SIZE_MAX / 2) {
        return false;
    }
    size_t new_cap = graph->capacity * 2;
    if (new_cap > SIZE_MAX / sizeof(Station)) {
        return false;
    }

    Station *tmp = realloc(graph->stations, new_cap * sizeof(Station));
    if (!tmp) {
        return false;
    }
    graph->stations = tmp;
    graph->capacity = new_cap;
    return true;
}

static AdjNode *create_adj_node(int dest_id, double distance_km, int travel_time_min) {
    AdjNode *node = malloc(sizeof(AdjNode));
    if (!node) {
        return NULL;
    }
    node->dest_id = dest_id;
    node->distance_km = distance_km;
    node->travel_time_min = travel_time_min;
    node->next = NULL;
    return node;
}

static bool remove_directed_edge(Station *station, int target_id) {
    AdjNode *prev = NULL;
    AdjNode *curr = station->head;
    while (curr) {
        if (curr->dest_id == target_id) {
            if (prev) {
                prev->next = curr->next;
            } else {
                station->head = curr->next;
            }
            free(curr);
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

Graph *graph_create(size_t initial_capacity) {
    size_t cap = initial_capacity > 0 ? initial_capacity : GRAPH_DEFAULT_CAPACITY;
    if (cap > SIZE_MAX / sizeof(Station)) {
        return NULL;
    }

    Graph *graph = malloc(sizeof(Graph));
    if (!graph) {
        return NULL;
    }

    graph->stations = malloc(cap * sizeof(Station));
    if (!graph->stations) {
        free(graph);
        return NULL;
    }

    graph->count = 0;
    graph->capacity = cap;
    graph->edge_count = 0;
    return graph;
}

int graph_add_station(Graph *graph, const char *name) {
    if (!graph || !name || name[0] == '\0') {
        return -1;
    }
    if (graph->count >= (size_t)INT_MAX) {
        return -1;
    }
    if (!graph_ensure_capacity(graph)) {
        return -1;
    }

    char *name_copy = dup_string(name);
    if (!name_copy) {
        return -1;
    }

    int id = (int)graph->count;
    graph->stations[id].id = id;
    graph->stations[id].name = name_copy;
    graph->stations[id].head = NULL;
    graph->count++;
    return id;
}

int graph_lookup_station(const Graph *graph, const HashTable *ht, const char *name) {
    if (!graph || !ht || !name) {
        return -1;
    }
    int id = ht_find(ht, name);
    return is_valid_id(graph, id) ? id : -1;
}

bool graph_has_connection(const Graph *graph, int u_id, int v_id) {
    if (!is_valid_id(graph, u_id) || !is_valid_id(graph, v_id)) {
        return false;
    }

    const AdjNode *curr = graph->stations[u_id].head;
    while (curr) {
        if (curr->dest_id == v_id) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

bool graph_add_connection(Graph *graph,
                          int u_id,
                          int v_id,
                          double distance_km,
                          int travel_time_min) {
    if (!is_valid_id(graph, u_id) || !is_valid_id(graph, v_id) || u_id == v_id) {
        return false;
    }
    if (!(distance_km > 0.0) || !isfinite(distance_km) || travel_time_min <= 0) {
        return false;
    }
    if (graph_has_connection(graph, u_id, v_id)) {
        return false;
    }

    /* Allocate both halves before linking so OOM never leaves a one-way edge. */
    AdjNode *uv = create_adj_node(v_id, distance_km, travel_time_min);
    AdjNode *vu = create_adj_node(u_id, distance_km, travel_time_min);
    if (!uv || !vu) {
        free(uv);
        free(vu);
        return false;
    }

    uv->next = graph->stations[u_id].head;
    graph->stations[u_id].head = uv;

    vu->next = graph->stations[v_id].head;
    graph->stations[v_id].head = vu;

    graph->edge_count++;
    return true;
}

bool graph_remove_connection(Graph *graph, int u_id, int v_id) {
    if (!is_valid_id(graph, u_id) || !is_valid_id(graph, v_id) || u_id == v_id) {
        return false;
    }

    bool removed_uv = remove_directed_edge(&graph->stations[u_id], v_id);
    bool removed_vu = remove_directed_edge(&graph->stations[v_id], u_id);
    if (!removed_uv && !removed_vu) {
        return false;
    }

    if (graph->edge_count > 0) {
        graph->edge_count--;
    }
    return true;
}

const char *graph_station_name(const Graph *graph, int station_id) {
    if (!is_valid_id(graph, station_id)) {
        return NULL;
    }
    return graph->stations[station_id].name;
}

size_t graph_station_count(const Graph *graph) {
    return graph ? graph->count : 0;
}

size_t graph_edge_count(const Graph *graph) {
    return graph ? graph->edge_count : 0;
}

void graph_print(const Graph *graph) {
    if (!graph) {
        return;
    }

    printf("\n--- Metro Network (%lu stations, %lu connections) ---\n",
           (unsigned long)graph->count,
           (unsigned long)graph->edge_count);
    for (size_t i = 0; i < graph->count; i++) {
        printf("[%2d] %-22s -> ", graph->stations[i].id, graph->stations[i].name);
        const AdjNode *curr = graph->stations[i].head;
        if (!curr) {
            printf("(no connections)");
        }
        while (curr) {
            printf("%s (%.2f km, %d min)",
                   graph->stations[curr->dest_id].name,
                   curr->distance_km,
                   curr->travel_time_min);
            if (curr->next) {
                printf(" | ");
            }
            curr = curr->next;
        }
        printf("\n");
    }
}

void graph_destroy(Graph *graph) {
    if (!graph) {
        return;
    }

    for (size_t i = 0; i < graph->count; i++) {
        AdjNode *curr = graph->stations[i].head;
        while (curr) {
            AdjNode *next = curr->next;
            free(curr);
            curr = next;
        }
        free(graph->stations[i].name);
    }
    free(graph->stations);
    free(graph);
}
