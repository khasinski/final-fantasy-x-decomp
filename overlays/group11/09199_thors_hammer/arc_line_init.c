#include "shared/particle/particle_tracker.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_th_line_class; /* EgoThLine */

void EgoThLine_init(ParticleTrackerInit *a)
{
    EgoLinkChild(&a->node->node, (EgoNode *)a->parent);
    a->node->node.klass = &g_ego_th_line_class;
    a->node->particle = a->particle;
    a->node->position[3] = 1.0f;
    a->node->flags = 0;
}
