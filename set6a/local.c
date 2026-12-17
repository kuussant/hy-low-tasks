#include <stdio.h>
#include <stdlib.h>
#include "arraylist.h"
#include "linkedlist.h"

void print_array(ArrayList* list) {
    int n = list->size;
    for (int i = 0; i < n; i++) {
        printf("%d ", array_list_get(list, i));
    }
    printf("\n");
}

void local_tests(void) {
    // You can use this file for testing functions locally

    int n = 10;

    // ArrayList *list1 = array_list_create();

    // array_list_insert(list1, 2);

    // print_array(list1);

    // array_list_insert(list1, 5);

    // print_array(list1);

    // array_list_insert(list1, 7);

    // print_array(list1);

    // array_list_insert(list1, 1);

    // print_array(list1);

    // array_list_insert(list1, 3);

    // print_array(list1);

    // array_list_insert(list1, 8);

    // print_array(list1);

    // array_list_free(list1);


    LinkedList *list = linked_list_create();

    linked_list_insert(list, 1);
    linked_list_insert(list, 2);
    linked_list_insert(list, 2);
    linked_list_insert(list, 3);
    linked_list_insert(list, 10);
    linked_list_insert(list, 4);
    linked_list_insert(list, 0);


    printf("%d\n", linked_list_get(list, 0));
    printf("%d\n", linked_list_get(list, 1));
    printf("%d\n", linked_list_get(list, 2));
    printf("%d\n", linked_list_get(list, 3));
    printf("%d\n", linked_list_get(list, 4));
    printf("%d\n", linked_list_get(list, 5));
    printf("%d\n", linked_list_get(list, 6));


    linked_list_free(list);
    // LinkedList *list2 = linked_list_create();
    // for (int i = 0; i < n; i++) {
    //     linked_list_insert(list2, (i + 1) * 3 % n);
    // }
    // for (int i = 0; i < n; i++) {
    //     printf("%d ", linked_list_get(list2, i));
    // }
    // printf("\n");
    // linked_list_free(list2);
}
