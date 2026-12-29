#ifndef FFX_P6_ATTACH_H
#define FFX_P6_ATTACH_H

#include "node.h"

typedef struct {
    EgoNode node;
    u16 capacity;
    u16 stride;
    u8 *storage;
} EgoTbl;

typedef struct {
    EgoTbl *obj;
    EgoNode *parent;
    u8 *storage;
    u16 capacity;
    u16 stride;
} EgoTblInit;

typedef struct {
    EgoNode node;
    u16 capacity;
    u16 stride;
    u8 *storage;
    u8 *segments[2];
    u16 lengths[2];
    u16 writeIndex;
    u16 usedCount;
    u16 readIndex;
} EgoRing;

typedef struct {
    EgoRing *obj;
    EgoNode *parent;
    u8 *storage;
    u16 capacity;
    u16 stride;
} EgoRingInit;

#if defined(__R5900__)
typedef char EgoRingLayout[
    sizeof(EgoTbl) == 0x24 &&
    offsetof(EgoRing, segments) == sizeof(EgoTbl) &&
    offsetof(EgoRing, readIndex) == 0x34 &&
    sizeof(EgoRing) == 0x38 ? 1 : -1];
#endif

static inline void EgoLinkChild(EgoNode *n, EgoNode *p)
{
    n->mark = 0xFF;
    n->last = n;
    n->first = n;
    n->parent = p;
    n->pausable = 0;
    if (p != 0) {
        n->next = p;
        n->prev = p->last;
        if (p->last == p) {
            p->first = n;
        } else {
            p->last->next = n;
        }
        p->last = n;
        p->count++;
    }
}

static inline void EgoAttachNode(EgoNode *n, EgoNode *p, EgoClass *klass)
{
    n->klass = klass;
    EgoLinkChild(n, p);
}

static inline void EgoAttachBuffer(EgoTblInit *a, EgoClass *klass)
{
    EgoAttachNode(&a->obj->node, a->parent, klass);
    a->obj->capacity = a->capacity;
    a->obj->storage = a->storage;
    a->obj->stride = a->stride;
}

static inline void EgoAttachRing(EgoRingInit *a, EgoClass *klass)
{
    EgoAttachNode(&a->obj->node, a->parent, klass);
    a->obj->capacity = a->capacity;
    a->obj->storage = a->storage;
    a->obj->stride = a->stride;
    a->obj->readIndex = 0;
    a->obj->usedCount = 0;
    a->obj->writeIndex = 0;
}

#endif
