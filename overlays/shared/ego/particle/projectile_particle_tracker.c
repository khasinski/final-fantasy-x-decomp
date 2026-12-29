#include "shared/particle/particle_tracker.h"
#include "shared/ego/node/attach.h"

/* Arguments of EgoThLine_init, see ego_th_line_init. */
typedef struct {
    ParticleTracker *tracker;
    EgoNode *parent;
    EgoThCst *particle;
} ThLineInit;

extern EgoClass g_ego_th_line_class; /* EgoThLine */

void EgoThLine_init(ThLineInit *msg)
{
    EgoLinkChild(&msg->tracker->node, msg->parent);
    msg->tracker->node.klass = &g_ego_th_line_class;
    msg->tracker->particle = msg->particle;
    msg->tracker->position[3] = 1.0f;
    msg->tracker->flags = 0;
}
