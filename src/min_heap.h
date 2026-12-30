#ifndef METRO_MIN_HEAP_H
#define METRO_MIN_HEAP_H

#include <stdbool.h>
#include <stddef.h>

/* Priority queue entry ordered by minimum cumulative distance. */
typedef struct HeapItem {
    int station_id;
    double distance;
} HeapItem;

/* Dynamically resizing binary min-heap. */
typedef struct MinHeap {
    HeapItem *data;
    size_t size;
    size_t capacity;
} MinHeap;

/* Allocates a min-heap with given initial capacity (defaults if 0). Returns NULL on OOM. */
MinHeap *heap_create(size_t initial_capacity);

/* Inserts (station_id, distance) into the heap, resizing dynamically if full. */
bool heap_push(MinHeap *heap, int station_id, double distance);

/* Removes the item with minimum distance into *out_item. Returns false if empty. */
bool heap_pop(MinHeap *heap, HeapItem *out_item);

/* Returns true if heap is NULL or empty. */
bool heap_is_empty(const MinHeap *heap);

/* Returns the number of items currently in the heap. */
size_t heap_size(const MinHeap *heap);

/* Frees the internal heap array and the MinHeap struct (NULL-safe). */
void heap_destroy(MinHeap *heap);

#endif /* METRO_MIN_HEAP_H */
