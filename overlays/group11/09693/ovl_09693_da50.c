#include "particle_tracker.h"
#include "p6_attach.h"

/* Arguments of EgoThLine_init, see ego_th_line_init. */
typedef struct {
    ParticleTracker *tracker;
    EgoNode *parent;
    ParticleNode *particle;
} ThLineInit;

extern EgoClass g_vtable_da50; /* EgoThLine */

void EgoThLine_init(ThLineInit *arg)
{
    EgoLinkChild(&arg->tracker->node, arg->parent);
    arg->tracker->node.klass = &g_vtable_da50;
    arg->tracker->particle = arg->particle;
    arg->tracker->position[3] = 1.0f;
    arg->tracker->flags = 0;
}
