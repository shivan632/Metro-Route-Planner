#ifndef METRO_STACK_H
#define METRO_STACK_H

#include <stdbool.h>
#include <stddef.h>

/* Linked-list LIFO stack storing integer station IDs. */
typedef struct StackNode {
    int station_id;
    struct StackNode *next;
} StackNode;

typedef struct Stack {
    StackNode *top;
    size_t size;
} Stack;

/* Allocates and initializes an empty stack. Returns NULL on allocation failure. */
Stack *stack_create(void);

/* Pushes station_id onto the top of the stack. Returns false on allocation failure. */
bool stack_push(Stack *stack, int station_id);

/* Pops the top station_id into *out_station_id. Returns false if stack is NULL or empty. */
bool stack_pop(Stack *stack, int *out_station_id);

/* Reads the top station_id into *out_station_id without removing it. */
bool stack_peek(const Stack *stack, int *out_station_id);

/* Returns true if stack is NULL or contains no elements. */
bool stack_is_empty(const Stack *stack);

/* Returns the number of elements currently stored in the stack. */
size_t stack_size(const Stack *stack);

/* Frees all nodes and the Stack struct itself (NULL-safe). */
void stack_destroy(Stack *stack);

#endif /* METRO_STACK_H */
