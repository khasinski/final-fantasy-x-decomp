#ifndef OVERLAYS_TYPES_NODE_H
#define OVERLAYS_TYPES_NODE_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct Node {
    void *vtbl;
    struct Node *prev;
    struct Node *next;
    struct Node *head;
    struct Node *tail;
    struct Node *parent;
    u16 count;
    u8 b1A;
    u8 b1B;
    u8 pad1C[0x08];
    int w24;
} Node;

#endif
