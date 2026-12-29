#ifndef FFX_EGO_SCREEN_SHAKE_H
#define FFX_EGO_SCREEN_SHAKE_H

#include "shared/ego/task_and_control_init.h"

/* Shake of the screen, the version of EgoShake with a start and an end strength. */
typedef struct {
    EgoNode node;
    float x, xRange;            /* 0x1C */
    float y, yRange;            /* 0x24 */
    float timer, frames;        /* 0x2C */
    u8 pad34[4];
    float strength, strengthRange; /* 0x38 */
    u8 flags;                   /* 0x40 */
} ScreenShake;

extern void EgoShake_start(void *);

/* Shakes the screen between the given limits; the strength falls from `strength` to `endStrength`. */
static __inline__ void screen_shake_start(ScreenShake *shake, float x, float xEnd, float y, float yEnd,
                                          float endStrength, float strength, float frames, int detach)
{
    struct { ScreenShake *shake; float x, xEnd, y, yEnd, endStrength, strength, frames; int detach; } m;
    m.shake = shake;
    m.x = x;
    m.xEnd = xEnd;
    m.y = y;
    m.yEnd = yEnd;
    m.endStrength = endStrength;
    m.strength = strength;
    m.frames = frames;
    m.detach = detach;
    EgoShake_start(&m);
}

#endif
