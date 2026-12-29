#include "orbit.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_cir_pos_class; /* EgoCirPos */

void EgoCirPos_init(AttachFollower *a0)
{
    OrbitFollower *follower = a0->node;

    EgoAttachNode(&follower->node, a0->parent, &g_ego_cir_pos_class);
    follower->basis = a0->basis;
    follower->progress = 0;
    follower->step = 0;
    follower->multiplier = 0;
}
