#include <stdlib.h>
#include "stack.h"

typedef struct Stack {
    int size;
    int capacity;
    int *items;
} Stack;

Stack* stack_create(void) {
    Stack *stack = malloc(sizeof(Stack));
    stack->size = 0;
    stack->capacity = 4;
    stack->items = malloc(sizeof(int) * stack->capacity);

    if (stack->items == NULL) {
        free(stack);
        return NULL;
    }

    return stack;
}

void stack_push(Stack *stack, int value) {
    if (stack->size == stack->capacity) {
        int new_capacity = stack->capacity * 2;
        int *new_items = realloc(stack->items, sizeof(int) * new_capacity);
        
        if (new_items == NULL) return;

        stack->capacity = new_capacity;
        stack->items = new_items;
    }
    stack->items[stack->size] = value;
    stack->size++;
}

void stack_pop(Stack *stack) {
    if (stack->size > 0) {
        stack->size--;
    }
}

int stack_top(Stack *stack) {
    return stack->items[stack->size - 1];
}

int stack_size(Stack *stack) {
    return stack->size;
}

void stack_free(Stack *stack) {
    free(stack->items);
    free(stack);
}
