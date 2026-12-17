typedef struct ArrayList ArrayList;

struct ArrayList {
  int *items;
  int capacity;
  int size;
};

ArrayList* array_list_create(void);
void array_list_insert(ArrayList *list, int value);
int array_list_get(ArrayList *list, int pos);
int array_list_size(ArrayList *list);
void array_list_free(ArrayList *list);
