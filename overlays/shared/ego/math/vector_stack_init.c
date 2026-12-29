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

void EgoVecStk_init(EgoVecStkInit *msg)
{
    EgoAttachNode(&msg->obj->ring.node, msg->parent, &g_ego_vec_stk_class);
    msg->obj->ring.capacity = msg->cap;
    msg->obj->source = msg->src;
    msg->obj->ring.storage = msg->buf;
    msg->obj->ring.stride = msg->stride;
    msg->obj->ring.usedCount = 0;
    msg->obj->ring.writeIndex = 0;
    msg->obj->ring.readIndex = 0;
}
