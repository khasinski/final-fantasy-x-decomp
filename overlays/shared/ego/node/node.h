#ifndef FFX_P6_NODE_H
#define FFX_P6_NODE_H

#include "shared/ego/ego.h"

/* The parent is the sentinel of the circular child list. */
typedef struct EgoNode {
    EgoClass *klass;        /* 0x00 */
    struct EgoNode *next;   /* 0x04 sibling (parent = end) */
    struct EgoNode *prev;   /* 0x08 */
    struct EgoNode *first;  /* 0x0C first child (self when empty) */
    struct EgoNode *last;   /* 0x10 last child (self when empty) */
    struct EgoNode *parent; /* 0x14 */
    u16 count;              /* 0x18 number of children */
    u8 mark;                /* 0x1A visit mark */
    u8 pausable;            /* 0x1B EgoCtrl_visit leaves the node and its children out while the game is paused */
} EgoNode;

typedef struct EgoAttachArg {
    EgoNode *node;
    EgoNode *parent;
} EgoAttachArg;

/* Visit packet shared by EgoNode and EgoCtrl. */
typedef struct EgoIter {
    EgoNode *cur;           /* 0x00 */
    u8 done;                /* 0x04 */
    u8 mark;                /* 0x05 */
    u8 pad06[10];
} EgoIter;

#if defined(__R5900__)
typedef char EgoNodeLayout[
    offsetof(EgoNode, first) == 0x0C &&
    offsetof(EgoNode, parent) == 0x14 &&
    offsetof(EgoNode, count) == 0x18 &&
    sizeof(EgoNode) == 0x1C &&
    offsetof(EgoIter, mark) == 5 ? 1 : -1];
#endif

typedef struct EgoFloat4 {
    float x, y, z, w;
} __attribute__((aligned(16))) EgoFloat4;

#endif
