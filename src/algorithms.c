#include "algorithms.h"

#include <float.h>
#include <stdio.h>
#include <stdlib.h>

#include "min_heap.h"
#include "queue.h"
#include "stack.h"

static bool is_valid_station(const Graph *graph, int station_id) {
    return graph && station_id >= 0 && (size_t)station_id < graph_station_count(graph);
}

/* Reconstructs and prints path src -> ... -> dest using a custom Stack. */
static bool print_path_with_stack(const Graph *graph,
                                  const int *parent,
                                  int src_id,
                                  int dest_id) {
    Stack *stack = stack_create();
    if (!stack) {
        fprintf(stderr, "Error: Out of memory during path reconstruction.\n");
        return false;
    }

    int curr = dest_id;
    while (curr != -1) {
        if (!stack_push(stack, curr)) {
            fprintf(stderr, "Error: Out of memory pushing route onto stack.\n");
            stack_destroy(stack);
            return false;
        }
        if (curr == src_id) {
            break;
        }
        curr = parent[curr];
    }

    int station_id = -1;
    bool first = true;
    while (stack_pop(stack, &station_id)) {
        if (!first) {
            printf(" -> ");
        }
        printf("%s", graph_station_name(graph, station_id));
        first = false;
    }
    printf("\n");

    stack_destroy(stack);
    return true;
}

void algo_dijkstra_route(const Graph *graph, int src_id, int dest_id) {
    if (!is_valid_station(graph, src_id) || !is_valid_station(graph, dest_id)) {
        printf("Invalid station selection.\n");
        return;
    }

    const char *src_name = graph_station_name(graph, src_id);
    const char *dest_name = graph_station_name(graph, dest_id);

    if (src_id == dest_id) {
        printf("\n[Shortest Route by Distance (Dijkstra)]\n");
        printf("Route      : %s\n", src_name);
        printf("Stops      : 0 connections (1 station)\n");
        printf("Distance   : 0.00 km\n");
        printf("Travel Time: 0 min\n");
        return;
    }

    size_t n = graph_station_count(graph);
    double *dist = malloc(n * sizeof(double));
    int *time_acc = calloc(n, sizeof(int));
    int *hops = calloc(n, sizeof(int));
    int *parent = malloc(n * sizeof(int));
    bool *visited = calloc(n, sizeof(bool));
    MinHeap *heap = heap_create(n);

    if (!dist || !time_acc || !hops || !parent || !visited || !heap) {
        fprintf(stderr, "Error: Out of memory running Dijkstra's algorithm.\n");
        goto cleanup;
    }

    for (size_t i = 0; i < n; i++) {
        dist[i] = DBL_MAX;
        parent[i] = -1;
    }

    dist[src_id] = 0.0;
    if (!heap_push(heap, src_id, 0.0)) {
        fprintf(stderr, "Error: Out of memory pushing source to min-heap.\n");
        goto cleanup;
    }

    while (!heap_is_empty(heap)) {
        HeapItem item;
        if (!heap_pop(heap, &item)) {
            break;
        }
        int u = item.station_id;
        /* Lazy deletion: skip stale heap entries already finalized with shorter distance. */
        if (visited[u] || item.distance > dist[u]) {
            continue;
        }
        visited[u] = true;

        if (u == dest_id) {
            break;
        }

        const AdjNode *edge = graph->stations[u].head;
        while (edge) {
            int v = edge->dest_id;
            if (!visited[v] && dist[u] + edge->distance_km < dist[v]) {
                dist[v] = dist[u] + edge->distance_km;
                time_acc[v] = time_acc[u] + edge->travel_time_min;
                hops[v] = hops[u] + 1;
                parent[v] = u;
                if (!heap_push(heap, v, dist[v])) {
                    fprintf(stderr, "Error: Out of memory updating priority queue.\n");
                    goto cleanup;
                }
            }
            edge = edge->next;
        }
    }

    printf("\n[Shortest Route by Distance (Dijkstra)]\n");
    if (parent[dest_id] == -1) {
        printf("No route exists between '%s' and '%s'.\n", src_name, dest_name);
    } else {
        printf("Route      : ");
        if (print_path_with_stack(graph, parent, src_id, dest_id)) {
            printf("Stops      : %d connections (%d stations)\n",
                   hops[dest_id], hops[dest_id] + 1);
            printf("Distance   : %.2f km\n", dist[dest_id]);
            printf("Travel Time: %d min\n", time_acc[dest_id]);
        }
    }

cleanup:
    heap_destroy(heap);
    free(visited);
    free(parent);
    free(hops);
    free(time_acc);
    free(dist);
}

void algo_bfs_route(const Graph *graph, int src_id, int dest_id) {
    if (!is_valid_station(graph, src_id) || !is_valid_station(graph, dest_id)) {
        printf("Invalid station selection.\n");
        return;
    }

    const char *src_name = graph_station_name(graph, src_id);
    const char *dest_name = graph_station_name(graph, dest_id);

    if (src_id == dest_id) {
        printf("\n[Route with Fewest Stations (BFS)]\n");
        printf("Route      : %s\n", src_name);
        printf("Stops      : 0 connections (1 station)\n");
        printf("Distance   : 0.00 km\n");
        printf("Travel Time: 0 min\n");
        return;
    }

    size_t n = graph_station_count(graph);
    bool *visited = calloc(n, sizeof(bool));
    int *parent = malloc(n * sizeof(int));
    int *hops = calloc(n, sizeof(int));
    double *dist_acc = calloc(n, sizeof(double));
    int *time_acc = calloc(n, sizeof(int));
    Queue *queue = queue_create();

    if (!visited || !parent || !hops || !dist_acc || !time_acc || !queue) {
        fprintf(stderr, "Error: Out of memory running BFS.\n");
        goto cleanup;
    }

    for (size_t i = 0; i < n; i++) {
        parent[i] = -1;
    }

    visited[src_id] = true;
    if (!queue_enqueue(queue, src_id)) {
        fprintf(stderr, "Error: Out of memory enqueueing source station.\n");
        goto cleanup;
    }

    while (!queue_is_empty(queue)) {
        int u = -1;
        if (!queue_dequeue(queue, &u)) {
            break;
        }
        if (u == dest_id) {
            break;
        }

        const AdjNode *edge = graph->stations[u].head;
        while (edge) {
            int v = edge->dest_id;
            if (!visited[v]) {
                visited[v] = true;
                parent[v] = u;
                hops[v] = hops[u] + 1;
                dist_acc[v] = dist_acc[u] + edge->distance_km;
                time_acc[v] = time_acc[u] + edge->travel_time_min;
                if (!queue_enqueue(queue, v)) {
                    fprintf(stderr, "Error: Out of memory growing BFS queue.\n");
                    goto cleanup;
                }
            }
            edge = edge->next;
        }
    }

    printf("\n[Route with Fewest Stations (BFS)]\n");
    if (!visited[dest_id]) {
        printf("No route exists between '%s' and '%s'.\n", src_name, dest_name);
    } else {
        printf("Route      : ");
        if (print_path_with_stack(graph, parent, src_id, dest_id)) {
            printf("Stops      : %d connections (%d stations)\n",
                   hops[dest_id], hops[dest_id] + 1);
            printf("Distance   : %.2f km\n", dist_acc[dest_id]);
            printf("Travel Time: %d min\n", time_acc[dest_id]);
        }
    }

cleanup:
    queue_destroy(queue);
    free(time_acc);
    free(dist_acc);
    free(hops);
    free(parent);
    free(visited);
}

void algo_dfs_reachability(const Graph *graph, int start_id) {
    if (!is_valid_station(graph, start_id)) {
        printf("Invalid starting station.\n");
        return;
    }

    size_t n = graph_station_count(graph);
    bool *visited = calloc(n, sizeof(bool));
    Stack *stack = stack_create();

    if (!visited || !stack) {
        fprintf(stderr, "Error: Out of memory running DFS reachability check.\n");
        goto cleanup;
    }

    if (!stack_push(stack, start_id)) {
        fprintf(stderr, "Error: Out of memory pushing start station to stack.\n");
        goto cleanup;
    }

    size_t reachable = 0;
    while (!stack_is_empty(stack)) {
        int u = -1;
        if (!stack_pop(stack, &u)) {
            break;
        }
        if (visited[u]) {
            continue;
        }
        visited[u] = true;
        reachable++;

        const AdjNode *edge = graph->stations[u].head;
        while (edge) {
            int v = edge->dest_id;
            if (!visited[v]) {
                if (!stack_push(stack, v)) {
                    fprintf(stderr, "Error: Out of memory pushing neighbor onto DFS stack.\n");
                    goto cleanup;
                }
            }
            edge = edge->next;
        }
    }

    const char *start_name = graph_station_name(graph, start_id);
    printf("\n[Network Reachability Check (DFS from '%s')]\n", start_name);
    if (reachable == n) {
        printf("All %lu stations are reachable from '%s'.\n",
               (unsigned long)n, start_name);
    } else {
        printf("Only %lu of %lu stations are reachable from '%s'.\n",
               (unsigned long)reachable, (unsigned long)n, start_name);
        printf("Unreachable stations:\n");
        for (size_t i = 0; i < n; i++) {
            if (!visited[i]) {
                printf("  - [%d] %s\n",
                       graph->stations[i].id,
                       graph->stations[i].name);
            }
        }
    }

cleanup:
    stack_destroy(stack);
    free(visited);
}
