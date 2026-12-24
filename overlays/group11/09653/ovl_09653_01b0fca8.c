#include "ego.h"

typedef struct NodeFCA8 {
    EgoClass *klass;
    struct NodeFCA8 *prev;
    struct NodeFCA8 *next;
    struct NodeFCA8 *tail;
    struct NodeFCA8 *head;
    struct NodeFCA8 *parent;
    u16 child_count;
    u8 flag_1a;
    u8 flag_1b;
    u8 pad1C[0x40];
    u16 f5C;
} NodeFCA8;

typedef struct {
    NodeFCA8 *obj;
    NodeFCA8 *child;
} ArgFCA8;

extern void EgoFlash_start_fade(ArgFCA8 *);

void EgoFlash_start_fade_and_detach(ArgFCA8 *args) {
    EgoFlash_start_fade(args);
    args->obj->f5C |= 1;
}

void EgoNode_push_front(ArgFCA8 *args) {
    NodeFCA8 *owner = args->obj;
    NodeFCA8 *node = args->child;
    node->prev = owner;
    owner->child_count++;
    node->next = owner->head;
    owner->head->prev = node;
    owner->head = node;
    node->parent = owner;
}

void EgoNode_detach(ArgFCA8 *args) {
    NodeFCA8 *n = args->obj;
    NodeFCA8 *p = n->parent;
    if (p != 0) {
        p->child_count--;
        if (n->prev == p) {
            p->head = n->next;
        } else {
            n->prev->next = n->next;
        }
        if (n->next == p) {
            n->next->tail = n->prev;
        } else {
            n->next->prev = n->prev;
        }
        n->next = n;
        n->prev = n;
        n->parent = 0;
    }
}
