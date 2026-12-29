/* Shared 09339-family -O0 init helper (136 B, 6 containers). */
#include "shared/ego/position_node.h"

extern EgoClass g_ego_optpos_class; /* EgoOptpos */
extern void EgoNode_attach(EgoOptposInit *);

void EgoOptpos_init(EgoOptposInit *a0)
{
    a0->obj->node.klass = &g_ego_optpos_class;
    EgoNode_attach(a0);
    a0->obj->pos[3] = 1.0f;
    a0->obj->chr = a0->chr;
    a0->obj->optIndex = a0->optIndex;
}
