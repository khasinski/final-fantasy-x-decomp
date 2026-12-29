#include "shared/ego/trail.h"

extern EgoClass g_ego_vec_stk_class; /* EgoVecStk */

void EgoVecStk_init(void *message)
{
    EgoVecStkInit *arg = message;

    EgoAttachNode(&arg->history->ring.node, arg->parent, &g_ego_vec_stk_class);
    arg->history->ring.capacity = arg->capacity;
    arg->history->source = arg->source;
    arg->history->ring.storage = arg->data;
    arg->history->ring.stride = arg->elementSize;
    arg->history->ring.usedCount = 0;
    arg->history->ring.writeIndex = 0;
    arg->history->ring.readIndex = 0;
}
