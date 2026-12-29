#include "shared/ego/node/ring.h"

extern EgoClass g_ego_vec_stk_class; /* EgoVecStk */

typedef struct {
    EgoSourceRing *obj;      /* 0x00 */
    EgoNode *parent;     /* 0x04 */
    u8 *buf;            /* 0x08 */
    u16 cap;            /* 0x0C */
    u16 stride;         /* 0x0E */
    EgoNode *src;        /* 0x10 */
} EgoVecStkInit;

void EgoVecStk_init(EgoVecStkInit *a)
{
    EgoAttachNode(&a->obj->ring.node, a->parent, &g_ego_vec_stk_class);
    a->obj->ring.capacity = a->cap;
    a->obj->source = a->src;
    a->obj->ring.storage = a->buf;
    a->obj->ring.stride = a->stride;
    a->obj->ring.usedCount = 0;
    a->obj->ring.writeIndex = 0;
    a->obj->ring.readIndex = 0;
}
