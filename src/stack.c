#include "stack.h"

#include <stdlib.h>

Stack *stack_create(void) {
    Stack *stack = malloc(sizeof(Stack));
    if (!stack) {
        return NULL;
    }
    stack->top = NULL;
    stack->size = 0;
    return stack;
}

bool stack_push(Stack *stack, int station_id) {
    if (!stack) {
        return false;
    }

    StackNode *node = malloc(sizeof(StackNode));
    if (!node) {
        return false;
    }

    node->station_id = station_id;
    node->next = stack->top;
    stack->top = node;
    stack->size++;
    return true;
}

bool stack_pop(Stack *stack, int *out_station_id) {
    if (!stack || !stack->top) {
        return false;
    }

    StackNode *node = stack->top;
    if (out_station_id) {
        *out_station_id = node->station_id;
    }
    stack->top = node->next;
    stack->size--;
    free(node);
    return true;
}

bool stack_peek(const Stack *stack, int *out_station_id) {
    if (!stack || !stack->top) {
        return false;
    }
    if (out_station_id) {
        *out_station_id = stack->top->station_id;
    }
    return true;
}

bool stack_is_empty(const Stack *stack) {
    return !stack || stack->size == 0;
}

size_t stack_size(const Stack *stack) {
    return stack ? stack->size : 0;
}

void stack_destroy(Stack *stack) {
    if (!stack) {
        return;
    }

    StackNode *curr = stack->top;
    while (curr) {
        StackNode *next = curr->next;
        free(curr);
        curr = next;
    }
    free(stack);
}
