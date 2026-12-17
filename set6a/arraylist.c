#include <stdlib.h>
#include "arraylist.h"
#include <string.h>

ArrayList* array_list_create(void) {
  ArrayList *new_array_list = malloc(sizeof(ArrayList));
  new_array_list->capacity = 8;
  new_array_list->items = malloc(sizeof(int) * new_array_list->capacity);
  new_array_list->size = 0;

  return new_array_list;
}

void array_list_insert(ArrayList *list, int value) {
  if (list->capacity == list->size) {
    list->capacity *= 2;
    list->items = realloc(list->items, sizeof(int) * list->capacity);
  }
  
  if (list->size >= 1) {
    int mid;
    int left = 0;
    int right = list->size - 1;
    int cur_val;

    while(left <= right) {
      mid = left + (right - left) / 2;
      
      cur_val = list->items[mid];
  
      if (cur_val < value) {
        left = mid + 1;
      } else if (cur_val > value) {
        right = mid - 1;
      } else {
        break;
      }
    }

    int next_pos;

    if (cur_val <= value) {
      next_pos = mid + 1;      
      // printf("Cur value %d, value %d, next pos %d, move %d to %d\n", cur_val, value, next_pos, list->size - next_pos, next_pos + 1); 
    } else {
      next_pos = mid;
      // printf("Cur value %d, value %d, next pos %d, move %d to %d\n", cur_val, value, next_pos, list->size - next_pos, next_pos + 1);
    }

    // if (next_pos == list->size) {
    //   list->items[list->size] = value;
    // } else {
    // }
    
    memmove(list->items + next_pos + 1, list->items + next_pos, (list->size - next_pos) * sizeof(int));
    list->items[next_pos] = value;
    list->size++;
  } else {
    list->items[list->size] = value;
    list->size++;
  }
}

int array_list_get(ArrayList *list, int pos) {
  return list->items[pos];
}

int array_list_size(ArrayList *list) {
  return list->size;
}

void array_list_free(ArrayList *list) {
  free(list->items);
  free(list);
}
