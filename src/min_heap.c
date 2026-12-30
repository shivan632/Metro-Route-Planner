#include "min_heap.h"

#include <stdint.h>
#include <stdlib.h>

#define HEAP_DEFAULT_CAPACITY 16U

static void heap_swap(HeapItem *a, HeapItem *b) {
    HeapItem tmp = *a;
    *a = *b;
    *b = tmp;
}

static void heap_sift_up(MinHeap *heap, size_t idx) {
    while (idx > 0) {
        size_t parent = (idx - 1) / 2;
        if (heap->data[parent].distance <= heap->data[idx].distance) {
            break;
        }
        heap_swap(&heap->data[parent], &heap->data[idx]);
        idx = parent;
    }
}

static void heap_sift_down(MinHeap *heap, size_t idx) {
    while (true) {
        size_t left = 2 * idx + 1;
        size_t right = 2 * idx + 2;
        size_t smallest = idx;

        if (left < heap->size &&
            heap->data[left].distance < heap->data[smallest].distance) {
            smallest = left;
        }
        if (right < heap->size &&
            heap->data[right].distance < heap->data[smallest].distance) {
            smallest = right;
        }
        if (smallest == idx) {
            break;
        }
        heap_swap(&heap->data[idx], &heap->data[smallest]);
        idx = smallest;
    }
}

static bool heap_ensure_capacity(MinHeap *heap) {
    if (heap->size < heap->capacity) {
        return true;
    }
    if (heap->capacity > SIZE_MAX / 2) {
        return false;
    }
    size_t new_cap = heap->capacity * 2;
    if (new_cap > SIZE_MAX / sizeof(HeapItem)) {
        return false;
    }

    HeapItem *tmp = realloc(heap->data, new_cap * sizeof(HeapItem));
    if (!tmp) {
        return false;
    }
    heap->data = tmp;
    heap->capacity = new_cap;
    return true;
}

MinHeap *heap_create(size_t initial_capacity) {
    size_t cap = initial_capacity > 0 ? initial_capacity : HEAP_DEFAULT_CAPACITY;
    if (cap > SIZE_MAX / sizeof(HeapItem)) {
        return NULL;
    }

    MinHeap *heap = malloc(sizeof(MinHeap));
    if (!heap) {
        return NULL;
    }

    heap->data = malloc(cap * sizeof(HeapItem));
    if (!heap->data) {
        free(heap);
        return NULL;
    }

    heap->size = 0;
    heap->capacity = cap;
    return heap;
}

bool heap_push(MinHeap *heap, int station_id, double distance) {
    if (!heap) {
        return false;
    }
    if (!heap_ensure_capacity(heap)) {
        return false;
    }

    heap->data[heap->size].station_id = station_id;
    heap->data[heap->size].distance = distance;
    heap_sift_up(heap, heap->size);
    heap->size++;
    return true;
}

bool heap_pop(MinHeap *heap, HeapItem *out_item) {
    if (!heap || heap->size == 0) {
        return false;
    }

    if (out_item) {
        *out_item = heap->data[0];
    }
    heap->size--;
    if (heap->size > 0) {
        heap->data[0] = heap->data[heap->size];
        heap_sift_down(heap, 0);
    }
    return true;
}

bool heap_is_empty(const MinHeap *heap) {
    return !heap || heap->size == 0;
}

size_t heap_size(const MinHeap *heap) {
    return heap ? heap->size : 0;
}

void heap_destroy(MinHeap *heap) {
    if (!heap) {
        return;
    }
    free(heap->data);
    free(heap);
}
