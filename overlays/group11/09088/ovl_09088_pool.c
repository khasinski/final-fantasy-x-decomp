#include "scene.h"

extern PoolNode D_01B049F8[1023];
extern u16 D_01B079EC;
extern u16 D_01B079EE;

PoolNode *effect_list_node_alloc_fixed_start(void);
void effect_list_node_free(PoolNode *node);
PoolNode *effect_list_find(ParticleList *list, void *val);

void effect_list_pool_init(void)
{
    int i;
    PoolNode *p = D_01B049F8;

    for (i = 0; i < 1023; i++, p++) {
        p->val = 0;
    }
    D_01B079EE = 0;
    D_01B079EC = 1023;
}

int effect_list_pool_free_count(void)
{
    return D_01B079EC;
}

void effect_list_init(ParticleList *list)
{
    list->links.val = 0;
    list->links.next = 0;
    list->links.prev = 0;
    list->count = 0;
}

int effect_list_push_front(ParticleList *list, void *val)
{
    PoolNode *node = effect_list_node_alloc_fixed_start();

    if (node == 0) {
        return 0;
    }
    if (list->links.prev == 0) {
        node->next = 0;
        node->prev = 0;
        list->links.next = node;
        list->links.prev = node;
    } else {
        node->prev = 0;
        node->next = list->links.prev;
        list->links.prev->prev = node;
        list->links.prev = node;
    }
    node->val = (PoolNode *)val;
    list->count++;
    return 1;
}

int effect_list_push_back(ParticleList *list, void *val)
{
    PoolNode *node = effect_list_node_alloc_fixed_start();

    if (node == 0) {
        return 0;
    }
    if (list->links.next == 0) {
        node->next = 0;
        node->prev = 0;
        list->links.next = node;
        list->links.prev = node;
    } else {
        node->prev = list->links.next;
        node->next = 0;
        list->links.next->next = node;
        list->links.next = node;
    }
    node->val = (PoolNode *)val;
    list->count++;
    return 1;
}

int effect_list_pop_front(ParticleList *list)
{
    PoolNode *node = list->links.prev;

    if (node == 0) {
        return 0;
    }
    list->links.prev = node->next;
    if (list->links.prev == 0) {
        list->links.next = 0;
    } else {
        list->links.prev->prev = 0;
    }
    if (list->links.val == node) {
        list->links.val = node->next;
    }
    effect_list_node_free(node);
    list->count--;
    return 1;
}

int effect_list_pop_back(ParticleList *list)
{
    PoolNode *node = list->links.next;

    if (node == 0) {
        return 0;
    }
    list->links.next = node->prev;
    if (list->links.next == 0) {
        list->links.prev = 0;
    } else {
        list->links.next->next = 0;
    }
    if (list->links.val == node) {
        list->links.val = node->next;
    }
    effect_list_node_free(node);
    list->count--;
    return 1;
}

int effect_list_remove(ParticleList *list, void *val)
{
    PoolNode *node = effect_list_find(list, val);

    if (node == 0) {
        return 0;
    }
    if (node == list->links.prev) {
        return effect_list_pop_front(list);
    }
    if (node == list->links.next) {
        return effect_list_pop_back(list);
    }
    if (list->links.val == node) {
        list->links.val = node->next;
    }
    node->prev->next = node->next;
    node->next->prev = node->prev;
    effect_list_node_free(node);
    list->count--;
    return 1;
}

void effect_list_clear(ParticleList *list)
{
    PoolNode *node = list->links.prev;
    PoolNode *next;

    if (node == 0) {
        return;
    }
    for (next = node->next; next != 0; node = next, next = next->next) {
        effect_list_node_free(node);
    }
    effect_list_init(list);
}

void effect_list_iter_prev(ParticleList *list)
{
    if (list->links.val != 0) {
        list->links.val = list->links.val->prev;
    }
}

void effect_list_iter_next(ParticleList *list)
{
    if (list->links.val != 0) {
        list->links.val = list->links.val->next;
    }
}

void *effect_list_front(ParticleList *list)
{
    PoolNode *node = list->links.prev;

    if (node == 0) {
        return 0;
    }
    return node->val;
}

void *effect_list_back(ParticleList *list)
{
    if (list->links.next == 0) {
        return 0;
    }
    return list->links.next->val;
}

void *effect_list_iter_get(ParticleList *list)
{
    if (list->links.val == 0) {
        return 0;
    }
    return list->links.val->val;
}

PoolNode *effect_list_node_alloc_fixed_start(void)
{
    int idx;
    PoolNode *node;

    if (D_01B079EC == 0) {
        return 0;
    }
    idx = D_01B079EE;
    while ((node = &D_01B049F8[idx])->val != 0) {
        idx = (idx + 2) % 1023;
    }
    D_01B079EC--;
    return node;
}

void effect_list_node_free(PoolNode *node)
{
    node->val = 0;
    D_01B079EC++;
}

PoolNode *effect_list_find(ParticleList *list, void *val)
{
    PoolNode *node = list->links.prev;

    while (node != 0) {
        if (node->val == (PoolNode *)val) {
            return node;
        }
        node = node->next;
    }
    return 0;
}
