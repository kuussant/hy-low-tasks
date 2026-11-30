#include <stdlib.h>
#include "heap.h"

struct Heap {
    int size;
    int capacity;
    int *items;
};

Heap* heap_create(void) {
    Heap *heap = malloc(sizeof(Heap));
    heap->size = 0;
    heap->capacity = 3;
    heap->items = malloc(sizeof(int) * heap->capacity);

    if (heap->items == NULL) {
        free(heap);
        return NULL;
    }

    return heap;
}

void heap_push(Heap *heap, int value) {
    if (heap->size == heap->capacity) {
        int new_capacity = heap->capacity * 2;
        int *new_items = realloc(heap->items, sizeof(int) * new_capacity);
        
        if (new_items == NULL) return;

        heap->capacity = new_capacity;
        heap->items = new_items;
    }
    
    heap->items[heap->size] = value;
    heap->size++;

    int size = heap->size;
    int k = size;
    int k_parent;
    int parent;

    while (1) {
        k_parent = k / 2;

        if (k_parent == 0) break;

        parent = heap->items[k_parent - 1];

        if (value < parent) {
            heap->items[k - 1] = parent;
            heap->items[k_parent - 1] = value;
        } else {
            break;
        };

        k = k_parent;
    }
}

void heap_pop(Heap *heap) {
    if (heap->size == 0) return;

    int k = 1;
    int k_child;
    int cur_child;
    int left_child;
    int right_child;

    heap->items[k - 1] = heap->items[heap->size - 1];
    heap->size--;

    while(k * 2 <= heap->size) {
        left_child = heap->items[k * 2 - 1];
        right_child = heap->items[k * 2];
        
        if (left_child < right_child) {
            k_child = k * 2;
            cur_child = left_child;
        } else {
            k_child = k * 2 + 1;
            cur_child = right_child;
        }

        if (heap->items[k - 1] > cur_child) {
            heap->items[k_child - 1] = heap->items[k - 1];
            heap->items[k - 1] = cur_child;
            k = k_child;
        } else break;
    }
}

int heap_top(Heap *heap) {
    return heap->items[0];
}

int heap_size(Heap *heap) {
    return heap->size;
}

void heap_free(Heap *heap) {
    free(heap->items);
    free(heap);
}

void print_items(Heap *heap) {
    for (int i = 0; i < heap->size; i++) {
        if (i != 0) {
            printf(", ");
        }

        printf("%d", heap->items[i]);
    }

    printf("\n");
}
