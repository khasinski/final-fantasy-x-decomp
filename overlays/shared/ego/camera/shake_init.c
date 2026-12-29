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
    } *msg = raw;
    EgoShake *shake = msg->node;

    shake->x = msg->x;
    shake->xRange = msg->xEnd - msg->x;
    shake->y = msg->y;
    shake->yRange = msg->yEnd - msg->y;
    shake->frames = msg->frames;
    shake->flags |= 1;
    if (msg->detach != 0) {
        shake->flags |= 2;
    }
}

void EgoShake_init(void *raw)
{
    struct {
        EgoShake *node;
        EgoNode *parent;
    } *msg = raw;
    EgoShake *shake = msg->node;

    EgoAttachNode(&shake->node, msg->parent, &g_ego_shake_class);
    shake->flags = 0;
}
