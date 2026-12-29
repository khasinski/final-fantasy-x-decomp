#include "shared/ego/objects.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_shake_class; /* EgoShake */

void EgoShake_start(void *raw)
{
    struct {
        EgoShake *node;
        float x;
        float xEnd;
        float y;
        float yEnd;
        float frames;
        int detach;
    } *a0 = raw;
    EgoShake *n = a0->node;

    n->x = a0->x;
    n->xRange = a0->xEnd - a0->x;
    n->y = a0->y;
    n->yRange = a0->yEnd - a0->y;
    n->frames = a0->frames;
    n->flags |= 1;
    if (a0->detach != 0) {
        n->flags |= 2;
    }
}

void EgoShake_init(void *raw)
{
    struct {
        EgoShake *node;
        EgoNode *parent;
    } *a0 = raw;
    EgoShake *n = a0->node;

    EgoAttachNode(&n->node, a0->parent, &g_ego_shake_class);
    n->flags = 0;
}
