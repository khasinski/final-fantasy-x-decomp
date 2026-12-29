#include "orbit.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_cir_pos_class; /* EgoCirPos */

void EgoCirPos_init(AttachFollower *args)
{
    OrbitFollower *follower = args->node;

    EgoAttachNode(&follower->node, args->parent, &g_ego_cir_pos_class);
    follower->basis = args->basis;
    follower->progress = 0;
    follower->step = 0;
    follower->multiplier = 0;
}
