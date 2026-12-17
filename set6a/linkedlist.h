typedef struct ListNode ListNode;
typedef struct LinkedList LinkedList;

struct ListNode {
  int value;
  ListNode *prev, *next;
};

struct LinkedList {
  int size;
  ListNode *first, *last;
};

LinkedList* linked_list_create(void);
void linked_list_insert(LinkedList *list, int value);
int linked_list_get(LinkedList *list, int pos);
int linked_list_size(LinkedList *list);
void linked_list_free(LinkedList *list);
