#include "shared/particle/particle_tracker.h"
#include "shared/ego/node/attach.h"

/* Arguments of EgoThLine_init, see ego_th_line_init. */
typedef struct {
    ParticleTracker *tracker;
    EgoNode *parent;
    ParticleNode *particle;
} ThLineInit;

extern EgoClass g_ego_th_line_class; /* EgoThLine */

void EgoThLine_init(ThLineInit *arg)
{
    EgoLinkChild(&arg->tracker->node, arg->parent);
    arg->tracker->node.klass = &g_ego_th_line_class;
    arg->tracker->particle = arg->particle;
    arg->tracker->position[3] = 1.0f;
    arg->tracker->flags = 0;
}
