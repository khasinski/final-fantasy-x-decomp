#include "shared/ego/trail.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_dtt_tail_class; /* EgoDttTail */

void EgoDttTail_init(EgoDttTailInit *arg)
{
    EgoAttachNode(&arg->tail->node, arg->parent, &g_ego_dtt_tail_class);
    arg->tail->history = arg->history;
}
