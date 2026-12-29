#ifndef FFX_TARGET_TRACK_H
#define FFX_TARGET_TRACK_H

#include "common.h"

typedef struct {
    u8 pad00[4];
    float start[3], end[3];
    u8 pad1C[8];
    int delay;
    u8 pad28[4];
    u16 flags;
    u8 pad2E[2];
} TargetTrack;

#endif
