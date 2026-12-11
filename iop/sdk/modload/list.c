/* MODLOAD - circular doubly linked lists. */
#include "modload.h"

void list_init(list_t *head)
{
    head->next = head;
    head->prev = head;
}

int list_empty(list_t *head)
{
    return head->next == head;
}

void list_remove(list_t *item)
{
    item->next->prev = item->prev;
    item->prev->next = item->next;
}

/* Not referenced: true for an empty list or one with a single item. */
int list_is_short(list_t *head)
{
    return head->prev == head->next;
}

void list_insert_before(list_t *pos, list_t *item)
{
    item->next = pos;
    item->prev = pos->prev;
    pos->prev = item;
    item->prev->next = item;
}
