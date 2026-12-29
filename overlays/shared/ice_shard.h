#ifndef FFX_ICE_SHARD_H
#define FFX_ICE_SHARD_H

#include "common.h"

/* One piece of the ice block that Diamond Dust breaks (0xD0 bytes). Each record drives two transforms,
 * a pair of mesh materials, and two independent UV phases. The field names are guessed from their use. */
typedef struct {
    float pos[4];           /* 0x00: relative to the focus of the scene */
    float angles[4];        /* 0x10 */
    float velocity[4];      /* 0x20 */
    float acceleration[4];  /* 0x30 */
    float angularVelocity[4]; /* 0x40 */
    float angularAccel[4];  /* 0x50 */
    float lightAngles[4];   /* 0x60 */
    float lightStep[4];     /* 0x70 */
    float scale[4];         /* 0x80 */
    float uv[2];            /* 0x90 */
    float uvStep[2];        /* 0x98 */
    s32 fadeDuration;       /* 0xA0 */
    s32 fadeLeft;           /* 0xA4 */
    s32 hold;               /* 0xA8: frames before the fade */
    s32 delay;              /* 0xAC: frames before the piece moves */
    s32 scaleDuration;      /* 0xB0 */
    s32 scaleLeft;          /* 0xB4 */
    s32 color1;             /* 0xB8 */
    s32 color2;             /* 0xBC */
    s32 material;           /* 0xC0: 0..2, the size of the piece */
    s32 tint;               /* 0xC4 */
    u8 padC8[8];
} IceShard;

#endif
