#ifndef FFX_P6_NODE_H
#define FFX_P6_NODE_H

#include "ego.h"

/* Keep the old spelling and raw view only for callers outside the 09047
 * conversion. New calls use the descriptor, including its non-code prefix. */
typedef union EgoNodeClass {
    EgoClass descriptor;
    void (*fn[8])();
} EgoNodeClass;
typedef EgoNodeClass P6NodeVt;

/* The parent is the sentinel of the circular child list. */
typedef struct P6Node {
    EgoNodeClass *vt;       /* 0x00 */
    struct P6Node *next;    /* 0x04 sibling (parent = end) */
    struct P6Node *prev;    /* 0x08 */
    struct P6Node *first;   /* 0x0C first child (self when empty) */
    struct P6Node *last;    /* 0x10 last child (self when empty) */
    struct P6Node *parent;  /* 0x14 */
    u16 count;              /* 0x18 number of children */
    u8 mark;                /* 0x1A visit mark */
    u8 b1B;                 /* 0x1B */
} EgoNode;
typedef EgoNode P6Node;

typedef struct P6AttachArg {
    P6Node *node;
    P6Node *parent;
} P6AttachArg;

/* Visit packet shared by EgoNode and EgoCtrl. */
typedef struct P6Iter {
    P6Node *cur;            /* 0x00 */
    u8 done;                /* 0x04 */
    u8 mark;                /* 0x05 */
    u8 pad06[10];
} P6Iter;

#if defined(__R5900__)
typedef char EgoNodeLayout[
    offsetof(EgoNode, first) == 0x0C &&
    offsetof(EgoNode, parent) == 0x14 &&
    offsetof(EgoNode, count) == 0x18 &&
    sizeof(EgoNode) == 0x1C &&
    offsetof(P6Iter, mark) == 5 ? 1 : -1];
#endif

typedef struct P6Vec {
    float x, y, z, w;
} __attribute__((aligned(16))) P6Vec;

#endif
