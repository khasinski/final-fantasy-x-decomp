/* Shared 09339-family -O0 init helper (136 B, 6 containers). */
#include "shared/ego/position_node.h"

extern EgoClass g_ego_optpos_class; /* EgoOptpos */
extern void EgoNode_attach(EgoOptposInit *);

void EgoOptpos_init(EgoOptposInit *msg)
{
    msg->obj->node.klass = &g_ego_optpos_class;
    EgoNode_attach(msg);
    msg->obj->pos[3] = 1.0f;
    msg->obj->chr = msg->chr;
    msg->obj->optIndex = msg->optIndex;
}
