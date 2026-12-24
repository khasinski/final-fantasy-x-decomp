#ifndef FFX_EGO_TRAIL_H
#define FFX_EGO_TRAIL_H

#include "p6_overlay.h"

/* Ribbon behind a moving point: EgoVecStk collects the positions, EgoDttTail draws them. */

/* Ring buffer of the last positions of `source` (EgoVecStk). */
typedef struct EgoVecStk {
    EgoNode node;
    u16 capacity;               /* 0x1C */
    u16 elementSize;            /* 0x1E */
    void *data;                 /* 0x20 */
    u8 pad24[0x14];             /* read and write positions, see ovl_09196_01b0b2f8.c */
    EgoVec *source;             /* 0x38 */
} EgoVecStk;

typedef struct EgoDttTail {
    EgoNode node;
    EgoVecStk *history;         /* 0x1C */
    s16 priority;               /* 0x20 */
    u8 pad22[2];
} EgoDttTail;

typedef struct EgoDttTailInit {
    EgoDttTail *tail;
    EgoNode *parent;
    EgoVecStk *history;
} EgoDttTailInit;

/* Position that is the sum of two others. */
typedef struct EgoSumVec {
    EgoVec base;
    EgoVec *a, *b;              /* 0x30 */
    u8 pad38[8];
} EgoSumVec;

#if defined(__R5900__)
typedef char EgoTrailLayout[
    offsetof(EgoVecStk, source) == 0x38 && sizeof(EgoVecStk) == 0x3C &&
    offsetof(EgoDttTail, priority) == 0x20 && sizeof(EgoDttTail) == 0x24 &&
    offsetof(EgoSumVec, b) == 0x34 && sizeof(EgoSumVec) == 0x40 ? 1 : -1];
#endif

extern void EgoVecStk_init(void *);
extern void EgoVecStk_detach(void *);
extern void EgoDttTail_init(EgoDttTailInit *);
extern void EgoDttTail_detach(void *);
extern void EgoSumVec_init(void *);
extern void EgoSumVec_detach_thunk(void *);

static __inline__ void ego_vec_stk_init(EgoVecStk *history, EgoNode *parent, void *data, u16 capacity, u16 elementSize,
                                        EgoVec *source)
{
    struct { EgoVecStk *history; EgoNode *parent; void *data; u16 capacity, elementSize; EgoVec *source; } m;
    m.history = history;
    m.parent = parent;
    m.data = data;
    m.capacity = capacity;
    m.elementSize = elementSize;
    m.source = source;
    EgoVecStk_init(&m);
}

static __inline__ void ego_vec_stk_detach(EgoVecStk *history)
{
    EgoVecStk *m = history;
    EgoVecStk_detach(&m);
}

static __inline__ void ego_dtt_tail_init(EgoDttTail *tail, EgoNode *parent, EgoVecStk *history)
{
    EgoDttTailInit m;
    m.tail = tail;
    m.parent = parent;
    m.history = history;
    EgoDttTail_init(&m);
}

static __inline__ void ego_dtt_tail_detach(EgoDttTail *tail)
{
    EgoDttTail *m = tail;
    EgoDttTail_detach(&m);
}

static __inline__ void ego_sum_vec_init(EgoSumVec *position, EgoNode *parent, EgoVec *a, EgoVec *b)
{
    struct { EgoSumVec *position; EgoNode *parent; EgoVec *a, *b; } m;
    m.position = position;
    m.parent = parent;
    m.a = a;
    m.b = b;
    EgoSumVec_init(&m);
}

static __inline__ void ego_sum_vec_detach(EgoSumVec *position)
{
    EgoSumVec *m = position;
    EgoSumVec_detach_thunk(&m);
}

#endif
