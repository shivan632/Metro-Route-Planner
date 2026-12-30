#ifndef METRO_QUEUE_H
#define METRO_QUEUE_H

#include <stdbool.h>
#include <stddef.h>

/* Linked-list FIFO queue storing integer station IDs. */
typedef struct QueueNode {
    int station_id;
    struct QueueNode *next;
} QueueNode;

typedef struct Queue {
    QueueNode *front;
    QueueNode *rear;
    size_t size;
} Queue;

/* Allocates and initializes an empty queue. Returns NULL on allocation failure. */
Queue *queue_create(void);

/* Appends station_id to the rear of the queue. Returns false on allocation failure. */
bool queue_enqueue(Queue *queue, int station_id);

/* Removes the front station_id into *out_station_id. Returns false if NULL or empty. */
bool queue_dequeue(Queue *queue, int *out_station_id);

/* Returns true if queue is NULL or contains no elements. */
bool queue_is_empty(const Queue *queue);

/* Returns the number of elements currently stored in the queue. */
size_t queue_size(const Queue *queue);

/* Frees all nodes and the Queue struct itself (NULL-safe). */
void queue_destroy(Queue *queue);

#endif /* METRO_QUEUE_H */
