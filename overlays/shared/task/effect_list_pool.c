#include "shared/particle/effect_particle_api.h"

extern P8Node g_list_node_pool[1023];
extern u16 g_list_node_free_count;
extern u16 g_list_node_next_index;

P8Node *effect_list_node_alloc(void);
void effect_list_node_free(P8Node *node);
P8Node *effect_list_find(P8List *list, void *val);

void effect_list_pool_init(void)
{
    int i;
    P8Node *p = g_list_node_pool;

    for (i = 0; i < 1023; i++, p++) {
        p->val = 0;
    }
    g_list_node_next_index = 0;
    g_list_node_free_count = 1023;
}

int effect_list_pool_free_count(void)
{
    return g_list_node_free_count;
}

void effect_list_init(P8List *list)
{
    list->links.iter.cur = 0;
    list->links.node.next = 0;
    list->links.node.prev = 0;
    list->count = 0;
}

int effect_list_push_front(P8List *list, void *val)
{
    P8Node *node = effect_list_node_alloc();

    if (node == 0) {
        return 0;
    }
    if (list->links.node.prev == 0) {
        node->next = 0;
        node->prev = 0;
        list->links.node.next = node;
        list->links.node.prev = node;
    } else {
        node->prev = 0;
        node->next = list->links.node.prev;
        list->links.node.prev->prev = node;
        list->links.node.prev = node;
    }
    node->val = val;
    list->count++;
    return 1;
}

int effect_list_push_back(P8List *list, void *val)
{
    P8Node *node = effect_list_node_alloc();

    if (node == 0) {
        return 0;
    }
    if (list->links.node.next == 0) {
        node->next = 0;
        node->prev = 0;
        list->links.node.next = node;
        list->links.node.prev = node;
    } else {
        node->prev = list->links.node.next;
        node->next = 0;
        list->links.node.next->next = node;
        list->links.node.next = node;
    }
    node->val = val;
    list->count++;
    return 1;
}

int effect_list_pop_front(P8List *list)
{
    P8Node *node = list->links.node.prev;

    if (node == 0) {
        return 0;
    }
    list->links.node.prev = node->next;
    if (list->links.node.prev == 0) {
        list->links.node.next = 0;
    } else {
        list->links.node.prev->prev = 0;
    }
    if (list->links.iter.cur == node) {
        list->links.iter.cur = node->next;
    }
    effect_list_node_free(node);
    list->count--;
    return 1;
}

int effect_list_pop_back(P8List *list)
{
    P8Node *node = list->links.node.next;

    if (node == 0) {
        return 0;
    }
    list->links.node.next = node->prev;
    if (list->links.node.next == 0) {
        list->links.node.prev = 0;
    } else {
        list->links.node.next->next = 0;
    }
    if (list->links.iter.cur == node) {
        list->links.iter.cur = node->next;
    }
    effect_list_node_free(node);
    list->count--;
    return 1;
}

int effect_list_remove(P8List *list, void *val)
{
    P8Node *node = effect_list_find(list, val);

    if (node == 0) {
        return 0;
    }
    if (node == list->links.node.prev) {
        return effect_list_pop_front(list);
    }
    if (node == list->links.node.next) {
        return effect_list_pop_back(list);
    }
    if (list->links.iter.cur == node) {
        list->links.iter.cur = node->next;
    }
    node->prev->next = node->next;
    node->next->prev = node->prev;
    effect_list_node_free(node);
    list->count--;
    return 1;
}

void effect_list_clear(P8List *list)
{
    P8Node *node = list->links.node.prev;
    P8Node *next;

    if (node == 0) {
        return;
    }
    for (next = node->next; next != 0; node = next, next = next->next) {
        effect_list_node_free(node);
    }
    effect_list_init(list);
}

void effect_list_iter_prev(P8List *list)
{
    if (list->links.iter.cur != 0) {
        list->links.iter.cur = list->links.iter.cur->prev;
    }
}

void effect_list_iter_next(P8List *list)
{
    if (list->links.iter.cur != 0) {
        list->links.iter.cur = list->links.iter.cur->next;
    }
}

void *effect_list_front(P8List *list)
{
    P8Node *node = list->links.node.prev;

    if (node == 0) {
        return 0;
    }
    return node->val;
}

void *effect_list_back(P8List *list)
{
    if (list->links.node.next == 0) {
        return 0;
    }
    return list->links.node.next->val;
}

void *effect_list_iter_get(P8List *list)
{
    if (list->links.iter.cur == 0) {
        return 0;
    }
    return list->links.iter.cur->val;
}

P8Node *effect_list_node_alloc(void)
{
    int idx;
    P8Node *node;

    if (g_list_node_free_count == 0) {
        return 0;
    }
    idx = g_list_node_next_index;
    while ((node = &g_list_node_pool[idx])->val != 0) {
        idx = (idx + 2) % 1023;
    }
#ifndef FFX_EFFECT_EARLY_POOL
    g_list_node_next_index = (g_list_node_next_index + 1) % 1023;
#endif
    g_list_node_free_count--;
    return node;
}

void effect_list_node_free(P8Node *node)
{
    node->val = 0;
    g_list_node_free_count++;
}

P8Node *effect_list_find(P8List *list, void *val)
{
    P8Node *node = list->links.node.prev;

    while (node != 0) {
        if (node->val == val) {
            return node;
        }
        node = node->next;
    }
    return 0;
}
