#include "shared/ego/node/attach.h"

/* ScreenShake of shared/ego/camera/screen_shake.h, with the current strength at 0x34. */
typedef struct {
    EgoNode node;
    float x, xRange;            /* 0x1C */
    float y, yRange;            /* 0x24 */
    float timer, frames;        /* 0x2C */
    float level;                /* 0x34 */
    float strength, strengthRange; /* 0x38 */
    u8 flags;                   /* 0x40 bit 0: runs, bit 1: detach at the end */
} EgoShake;

typedef struct {
    EgoShake *shake;
    float x, xEnd;
    float y, yEnd;
    float endStrength, strength;
    float frames;
    int detach;
} EgoShakeStart;

extern EgoClass g_ego_shake_class; /* EgoShake */

void EgoShake_start(EgoShakeStart *a)
{
    EgoShake *shake = a->shake;

    shake->x = a->x;
    shake->xRange = a->xEnd - a->x;
    shake->y = a->y;
    shake->yRange = a->yEnd - a->y;
    shake->frames = a->frames;
    shake->timer = a->frames;
    shake->strength = a->strength;
    shake->strengthRange = a->strength - a->endStrength;
    shake->flags |= 1;
    if (a->detach != 0) {
        shake->flags |= 2;
    }
}

void EgoShake_init(EgoAttachArg *a)
{
    EgoShake *shake = (EgoShake *)a->node;

    EgoAttachNode(&shake->node, a->parent, &g_ego_shake_class);
    shake->flags = 0;
    shake->level = 0.0f;
}
