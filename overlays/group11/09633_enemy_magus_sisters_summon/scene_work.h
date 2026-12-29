#ifndef FFX_09633_SCENE_H
#define FFX_09633_SCENE_H

#include "group11/09555_magus_sisters_summon/magus_scene.h"

typedef struct {
    MagusParticle particles[20];
    P8Mtx chrMatrices[6];       /* 0x17C0 in the order of poses */
    MagusPose poses[6];         /* 0x1940 0 to 2: targets -1, 1 and 2 (places of the left, center and right sister),
                                 * 3 to 5: the models of the sisters */
    P8Vec origin;               /* 0x1A00 */
    P8Vec glideStart[3];        /* 0x1A10 left, center, right */
    P8Vec glideEnd[3];          /* 0x1A40 */
    ColorTrack flashes[2];      /* 0x1A70 */
    P8Fade fades[2];            /* 0x1BB0 0: change at once, 1: change over time */
    u8 pad1C30[0x50];
    ScreenProjection blurs[3];  /* 0x1C80 one per revealed sister */
    u8 pad2040[0x230];
    float yaw;                  /* 0x2270 */
    u8 pad2274[0xC];
    s32 glideFrames[3];         /* 0x2280 frames left */
    s32 finished;               /* 0x228C the script has ended */
} MagusSummonWork;

#endif
