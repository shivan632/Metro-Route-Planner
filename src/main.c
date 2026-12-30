#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "algorithms.h"
#include "file_io.h"
#include "graph.h"
#include "hash_table.h"

#define DEFAULT_DATA_PATH "data/metro_network.txt"
#define INITIAL_GRAPH_CAP 16U
#define INITIAL_HT_BUCKETS 31U

/* Reads a trimmed line of arbitrary length from stdin.
 * Returns NULL on EOF or allocation failure (*out_eof indicates EOF). */
static char *read_stdin_line(const char *prompt, bool *out_eof) {
    *out_eof = false;
    if (prompt) {
        printf("%s", prompt);
        fflush(stdout);
    }

    size_t cap = 128;
    size_t len = 0;
    char *buf = malloc(cap);
    if (!buf) {
        return NULL;
    }

    int ch = 0;
    while ((ch = getchar()) != EOF) {
        if (ch == '\r') {
            continue;
        }
        if (ch == '\n') {
            break;
        }
        if (len + 1 >= cap) {
            if (cap > SIZE_MAX / 2) {
                free(buf);
                return NULL;
            }
            size_t new_cap = cap * 2;
            char *tmp = realloc(buf, new_cap);
            if (!tmp) {
                free(buf);
                return NULL;
            }
            buf = tmp;
            cap = new_cap;
        }
        buf[len++] = (char)ch;
    }

    if (ch == EOF && len == 0) {
        free(buf);
        *out_eof = true;
        return NULL;
    }

    buf[len] = '\0';

    /* Trim leading and trailing whitespace in place. */
    size_t start = 0;
    while (buf[start] != '\0' && isspace((unsigned char)buf[start])) {
        start++;
    }
    size_t end = len;
    while (end > start && isspace((unsigned char)buf[end - 1])) {
        end--;
    }

    size_t trimmed_len = end - start;
    if (start > 0 && trimmed_len > 0) {
        memmove(buf, buf + start, trimmed_len);
    }
    buf[trimmed_len] = '\0';
    return buf;
}

static bool is_valid_station_name(const char *name) {
    if (!name || name[0] == '\0') {
        return false;
    }
    for (const unsigned char *p = (const unsigned char *)name; *p != '\0'; p++) {
        if (*p == '|' || iscntrl(*p)) {
            return false;
        }
    }
    return true;
}

static bool parse_int_range(const char *str, int min_val, int max_val, int *out_val) {
    if (!str || str[0] == '\0') {
        return false;
    }
    errno = 0;
    char *endptr = NULL;
    long val = strtol(str, &endptr, 10);
    if (errno == ERANGE || endptr == str || *endptr != '\0') {
        return false;
    }
    if (val < min_val || val > max_val) {
        return false;
    }
    *out_val = (int)val;
    return true;
}

static bool parse_positive_double(const char *str, double *out_val) {
    if (!str || str[0] == '\0') {
        return false;
    }
    errno = 0;
    char *endptr = NULL;
    double val = strtod(str, &endptr);
    if (errno == ERANGE || endptr == str || *endptr != '\0') {
        return false;
    }
    if (!(val > 0.0) || !isfinite(val)) {
        return false;
    }
    *out_val = val;
    return true;
}

static int prompt_existing_station(const Graph *graph,
                                   const HashTable *ht,
                                   const char *prompt,
                                   bool *out_eof) {
    char *name = read_stdin_line(prompt, out_eof);
    if (!name) {
        return -1;
    }
    if (name[0] == '\0') {
        printf("Station name cannot be empty.\n");
        free(name);
        return -1;
    }

    int id = graph_lookup_station(graph, ht, name);
    if (id < 0) {
        printf("Station '%s' not found.\n", name);
    }
    free(name);
    return id;
}

static void handle_route_query(const Graph *graph,
                               const HashTable *ht,
                               bool use_dijkstra,
                               bool *out_eof) {
    if (graph_station_count(graph) == 0) {
        printf("Network is empty. Add stations first.\n");
        return;
    }

    int src_id = prompt_existing_station(graph, ht, "Enter source station     : ", out_eof);
    if (*out_eof || src_id < 0) {
        return;
    }
    int dest_id = prompt_existing_station(graph, ht, "Enter destination station: ", out_eof);
    if (*out_eof || dest_id < 0) {
        return;
    }

    if (use_dijkstra) {
        algo_dijkstra_route(graph, src_id, dest_id);
    } else {
        algo_bfs_route(graph, src_id, dest_id);
    }
}

static void handle_reachability(const Graph *graph, const HashTable *ht, bool *out_eof) {
    if (graph_station_count(graph) == 0) {
        printf("Network is empty. Add stations first.\n");
        return;
    }

    int start_id = prompt_existing_station(graph, ht, "Enter starting station   : ", out_eof);
    if (*out_eof || start_id < 0) {
        return;
    }
    algo_dfs_reachability(graph, start_id);
}

static void handle_add_station(Graph *graph, HashTable *ht, bool *is_dirty, bool *out_eof) {
    char *name = read_stdin_line("Enter new station name   : ", out_eof);
    if (!name) {
        return;
    }
    if (!is_valid_station_name(name)) {
        printf("Invalid station name (must be non-empty and cannot contain '|').\n");
        free(name);
        return;
    }
    if (ht_contains(ht, name)) {
        printf("Station '%s' already exists.\n", name);
        free(name);
        return;
    }

    int id = graph_add_station(graph, name);
    if (id < 0 || !ht_insert(ht, name, id)) {
        fprintf(stderr, "Error: Failed to add station '%s'.\n", name);
        free(name);
        return;
    }

    *is_dirty = true;
    printf("Added station [%d] '%s'.\n", id, graph_station_name(graph, id));
    free(name);
}

static void handle_add_connection(Graph *graph, const HashTable *ht, bool *is_dirty, bool *out_eof) {
    if (graph_station_count(graph) < 2) {
        printf("Need at least 2 stations to create a connection.\n");
        return;
    }

    int u = prompt_existing_station(graph, ht, "Enter first station      : ", out_eof);
    if (*out_eof || u < 0) {
        return;
    }
    int v = prompt_existing_station(graph, ht, "Enter second station     : ", out_eof);
    if (*out_eof || v < 0) {
        return;
    }
    if (u == v) {
        printf("Cannot connect a station to itself.\n");
        return;
    }
    if (graph_has_connection(graph, u, v)) {
        printf("Connection already exists between '%s' and '%s'.\n",
               graph_station_name(graph, u),
               graph_station_name(graph, v));
        return;
    }

    char *dist_str = read_stdin_line("Enter distance (km)      : ", out_eof);
    if (!dist_str) {
        return;
    }
    double dist = 0.0;
    if (!parse_positive_double(dist_str, &dist)) {
        printf("Distance must be a positive number.\n");
        free(dist_str);
        return;
    }
    free(dist_str);

    char *time_str = read_stdin_line("Enter travel time (min)  : ", out_eof);
    if (!time_str) {
        return;
    }
    int travel_time = 0;
    if (!parse_int_range(time_str, 1, INT_MAX, &travel_time)) {
        printf("Travel time must be a positive integer (minutes).\n");
        free(time_str);
        return;
    }
    free(time_str);

    if (!graph_add_connection(graph, u, v, dist, travel_time)) {
        fprintf(stderr, "Error: Could not add connection.\n");
        return;
    }

    *is_dirty = true;
    printf("Connection added: %s <-> %s (%.2f km, %d min).\n",
           graph_station_name(graph, u),
           graph_station_name(graph, v),
           dist,
           travel_time);
}

static void handle_remove_connection(Graph *graph,
                                     const HashTable *ht,
                                     bool *is_dirty,
                                     bool *out_eof) {
    if (graph_edge_count(graph) == 0) {
        printf("No connections exist in the network.\n");
        return;
    }

    int u = prompt_existing_station(graph, ht, "Enter first station      : ", out_eof);
    if (*out_eof || u < 0) {
        return;
    }
    int v = prompt_existing_station(graph, ht, "Enter second station     : ", out_eof);
    if (*out_eof || v < 0) {
        return;
    }

    if (!graph_remove_connection(graph, u, v)) {
        printf("No direct connection exists between '%s' and '%s'.\n",
               graph_station_name(graph, u),
               graph_station_name(graph, v));
        return;
    }

    *is_dirty = true;
    printf("Connection closed: %s <-> %s.\n",
           graph_station_name(graph, u),
           graph_station_name(graph, v));
}

static void print_menu(const Graph *graph, bool is_dirty) {
    printf("\n==================================================\n");
    printf("  METRO ROUTE PLANNER (Stations: %lu | Tracks: %lu)%s\n",
           (unsigned long)graph_station_count(graph),
           (unsigned long)graph_edge_count(graph),
           is_dirty ? " *" : "");
    printf("==================================================\n");
    printf("1. Show all stations and connections\n");
    printf("2. Find shortest route by distance (Dijkstra)\n");
    printf("3. Find route with fewest stations (BFS)\n");
    printf("4. Check reachability from a station (DFS)\n");
    printf("5. Add new station\n");
    printf("6. Add new connection\n");
    printf("7. Remove (close) a connection\n");
    printf("8. Save network to file\n");
    printf("9. Save and Exit\n");
    printf("--------------------------------------------------\n");
}

int main(int argc, char *argv[]) {
    const char *data_path = (argc > 1 && argv[1][0] != '\0') ? argv[1] : DEFAULT_DATA_PATH;

    Graph *graph = graph_create(INITIAL_GRAPH_CAP);
    HashTable *ht = ht_create(INITIAL_HT_BUCKETS);
    if (!graph || !ht) {
        fprintf(stderr, "Error: Out of memory initializing metro planner.\n");
        ht_destroy(ht);
        graph_destroy(graph);
        return EXIT_FAILURE;
    }

    if (!file_load_network(data_path, graph, ht)) {
        fprintf(stderr, "Startup aborted due to network load error.\n");
        ht_destroy(ht);
        graph_destroy(graph);
        return EXIT_FAILURE;
    }

    printf("Loaded %lu stations and %lu connections from '%s'.\n",
           (unsigned long)graph_station_count(graph),
           (unsigned long)graph_edge_count(graph),
           data_path);

    bool is_dirty = false;
    bool running = true;

    while (running) {
        print_menu(graph, is_dirty);

        bool eof = false;
        char *choice_str = read_stdin_line("Enter choice (1-9): ", &eof);
        if (eof) {
            printf("\nEOF detected. Exiting...\n");
            break;
        }
        if (!choice_str) {
            fprintf(stderr, "Error: Out of memory reading input.\n");
            break;
        }

        int choice = 0;
        if (!parse_int_range(choice_str, 1, 9, &choice)) {
            printf("Invalid choice. Please enter a number from 1 to 9.\n");
            free(choice_str);
            continue;
        }
        free(choice_str);

        switch (choice) {
            case 1:
                graph_print(graph);
                break;
            case 2:
                handle_route_query(graph, ht, true, &eof);
                break;
            case 3:
                handle_route_query(graph, ht, false, &eof);
                break;
            case 4:
                handle_reachability(graph, ht, &eof);
                break;
            case 5:
                handle_add_station(graph, ht, &is_dirty, &eof);
                break;
            case 6:
                handle_add_connection(graph, ht, &is_dirty, &eof);
                break;
            case 7:
                handle_remove_connection(graph, ht, &is_dirty, &eof);
                break;
            case 8:
                if (file_save_network(data_path, graph)) {
                    is_dirty = false;
                    printf("Network saved to '%s'.\n", data_path);
                }
                break;
            case 9:
                if (file_save_network(data_path, graph)) {
                    is_dirty = false;
                    printf("Network saved to '%s'.\n", data_path);
                } else {
                    fprintf(stderr, "Warning: Could not save network before exiting.\n");
                }
                running = false;
                break;
            default:
                break;
        }

        if (eof) {
            printf("\nEOF detected. Exiting...\n");
            if (is_dirty && file_save_network(data_path, graph)) {
                printf("Unsaved changes saved to '%s'.\n", data_path);
            }
            break;
        }
    }

    ht_destroy(ht);
    graph_destroy(graph);
    return EXIT_SUCCESS;
}
