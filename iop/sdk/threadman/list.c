/* THREADMAN: circular doubly linked lists */
#include "thcommon.h"

void list_init(struct list_head *list)
{
    list->next = list;
    list->prev = list;
}

int list_empty(struct list_head *list)
{
    return list->next == list;
}

void list_remove(struct list_head *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
}

/* true when `node` is the only entry of its list */
int list_node_is_last(struct list_head *node)
{
    return node->prev == node->next;
}

/* insert `node` before `list` (= at the tail when `list` is the head) */
void list_insert(struct list_head *list, struct list_head *node)
{
    node->next = list;
    node->prev = list->prev;
    list->prev = node;
    node->prev->next = node;
}
