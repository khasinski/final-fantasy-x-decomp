#include "shared/ego/camera/screen_shake.h"
#include "shared/ego/node/attach.h"

/* Arguments of EgoShake_start, see screen_shake_start. */
typedef struct {
    ScreenShake *shake;
    float x, xEnd, y, yEnd, endStrength, strength, frames;
    int detach;
} ScreenShakeStart;

typedef struct {
    ScreenShake *shake;
    EgoNode *parent;
} ScreenShakeInit;

extern EgoClass g_ego_shake_class; /* EgoShake */

void EgoShake_start(void *message)
{
    ScreenShakeStart *arg = message;
    ScreenShake *shake = arg->shake;

    shake->x = arg->x;
    shake->xRange = arg->xEnd - arg->x;
    shake->y = arg->y;
    shake->yRange = arg->yEnd - arg->y;
    shake->frames = arg->frames;
    shake->timer = arg->frames;
    shake->strength = arg->strength;
    shake->strengthRange = arg->strength - arg->endStrength;
    shake->flags |= 1;
    if (arg->detach) {
        shake->flags |= 2;
    }
}

void EgoShake_init(void *message)
{
    ScreenShakeInit *arg = message;
    ScreenShake *shake = arg->shake;

    EgoAttachNode(&shake->node, arg->parent, &g_ego_shake_class);
    shake->flags = 0;
    *(float *)shake->pad34 = 0.0f;      /* the strength of the last frame, see EgoShake_visit */
}
