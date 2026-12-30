#ifndef METRO_FILE_IO_H
#define METRO_FILE_IO_H

#include <stdbool.h>

#include "graph.h"
#include "hash_table.h"

/* Loads stations and bidirectional connections from path into graph and ht.
 * Validates format and weights; returns false on file or parse error. */
bool file_load_network(const char *path, Graph *graph, HashTable *ht);

/* Saves all stations and unique connections from graph to path atomically
 * via a temporary file so the existing file is never corrupted on write error. */
bool file_save_network(const char *path, const Graph *graph);

#endif /* METRO_FILE_IO_H */
