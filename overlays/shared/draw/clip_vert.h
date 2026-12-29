#ifndef OVL_CLIP_VERT_H
#define OVL_CLIP_VERT_H

#include "common.h"

typedef struct ClipVert {
    s32 x, y, z, w;
    float screenW;              /* W before the division */
    u8 clipped;
    u8 pad15[0xB];
} __attribute__((aligned(16))) ClipVert;

#endif /* OVL_CLIP_VERT_H */
