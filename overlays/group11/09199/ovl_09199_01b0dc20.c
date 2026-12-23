#include "particle_tracker.h"
#include "p6_attach.h"

extern EgoClass g_vt_dc20; /* EgoThLine */

void EgoThLine_init(ParticleTrackerInit *a)
{
    EgoLinkChild(&a->node->node, (EgoNode *)a->parent);
    a->node->node.klass = &g_vt_dc20;
    a->node->particle = a->particle;
    a->node->position[3] = 1.0f;
    a->node->flags = 0;
}
