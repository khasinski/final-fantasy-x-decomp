#include "particle_tracker.h"
#include "p6_attach.h"

typedef struct {
    EgoNode *node;
    EgoNode *parent;
    ParticleNode *particle;
} InitArgsDA18;

extern EgoClass g_vtable_da18; /* EgoThLine */

void ovl_09622_da18(InitArgsDA18 *args)
{
    InitArgsDA18 *a = args;
    EgoLinkChild(args->node, args->parent);

    {
        ParticleTracker *n2 = (ParticleTracker *)a->node;
        ParticleNode *particle = a->particle;
        n2->node.klass = &g_vtable_da18;
        n2->particle = particle;
        n2->position[3] = 1.0f;
        n2->flags = 0;
    }
}
