#include "shared/ego/trail.h"
#include "attach.h"

extern EgoClass g_ego_dtt_tail_class; /* EgoDttTail */

void EgoDttTail_init(EgoDttTailInit *msg)
{
    EgoAttachNode(&msg->tail->node, msg->parent, &g_ego_dtt_tail_class);
    msg->tail->history = msg->history;
}
