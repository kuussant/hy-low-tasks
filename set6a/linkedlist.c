#include <stdlib.h>
#include "linkedlist.h"

LinkedList* linked_list_create(void) {
  LinkedList *list = malloc(sizeof(LinkedList));
  list->size = 0;
  list->first = NULL;
  list->last = NULL;
  return list;
}

void linked_list_insert(LinkedList *list, int value) {
  ListNode *node = malloc(sizeof(ListNode));

  node->value = value;
  node->next = NULL;
  node->prev = NULL;

  if (list->size == 0) {
    list->first = node;
    list->last = node;
  } else {
    if (value <= list->first->value) {
      list->first->prev = node;
      node->next = list->first;
      list->first = node;
    } else if (value >= list->last->value) {
      list->last->next = node;
      node->prev = list->last;
      list->last = node;
    } else {
      ListNode *cur_node = list->first;

      for (int i = 0; i < list->size; i++) {
        if (cur_node->value <= value && value <= cur_node->next->value) {
          cur_node->next->prev = node;
          node->next = cur_node->next;
          cur_node->next = node;
          node->prev = cur_node;
          break;
        }

        cur_node = cur_node->next;
      }
    }
  }

  list->size++;
}

int linked_list_get(LinkedList *list, int pos) {
  int start_left = 1;

  if (pos + 1 > list->size / 2) start_left = 0;

  if (pos + 1 > list->size) return;

  ListNode *node;
  
  if (start_left) {
    for (int i = 0; i <= pos; i++) {
      if (i == 0) {
        node = list->first;
        continue;
      }

      node = node->next;
    }
  } else {
    int last_i = list->size - 1;
    
    for (int i = last_i; i >= pos; i--) {
      if (i == last_i) {
        node = list->last;
        continue;
      }

      node = node->prev;
    }
  }
  
  return node->value;
}

int linked_list_size(LinkedList *list) {
  return list->size;
}

void linked_list_free(LinkedList *list) {
  ListNode *node = list->first;
  while (node) {
    ListNode *next = node->next;
    free(node);
    node = next;
  }
  free(list);
}
