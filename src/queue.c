#include "queue.h"

#include <stdlib.h>

Queue *queue_create(void) {
    Queue *queue = malloc(sizeof(Queue));
    if (!queue) {
        return NULL;
    }
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
    return queue;
}

bool queue_enqueue(Queue *queue, int station_id) {
    if (!queue) {
        return false;
    }

    QueueNode *node = malloc(sizeof(QueueNode));
    if (!node) {
        return false;
    }

    node->station_id = station_id;
    node->next = NULL;

    if (queue->rear) {
        queue->rear->next = node;
    } else {
        queue->front = node;
    }
    queue->rear = node;
    queue->size++;
    return true;
}

bool queue_dequeue(Queue *queue, int *out_station_id) {
    if (!queue || !queue->front) {
        return false;
    }

    QueueNode *node = queue->front;
    if (out_station_id) {
        *out_station_id = node->station_id;
    }

    queue->front = node->next;
    if (!queue->front) {
        queue->rear = NULL;
    }
    queue->size--;
    free(node);
    return true;
}

bool queue_is_empty(const Queue *queue) {
    return !queue || queue->size == 0;
}

size_t queue_size(const Queue *queue) {
    return queue ? queue->size : 0;
}

void queue_destroy(Queue *queue) {
    if (!queue) {
        return;
    }

    QueueNode *curr = queue->front;
    while (curr) {
        QueueNode *next = curr->next;
        free(curr);
        curr = next;
    }
    free(queue);
}
