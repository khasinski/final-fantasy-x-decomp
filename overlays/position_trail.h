#ifndef FFX_OVERLAY_POSITION_TRAIL_H
#define FFX_OVERLAY_POSITION_TRAIL_H

#include "p6_overlay.h"

/* 09431:1B880 constructs this effect and registers 1B290 as its update. */
typedef struct {
    u8 pad00[0x18];
    u32 state;
    int pad1C, frame;
    u8 *animation;
    EgoStdMat *source;
    u8 pad2C[4];
    float history[4][4];
    EgoVec position, scale;
    EgoIVec rotation;
    EgoStdMat transform;
    u8 drawable[0xE8];
    int flags;
} PositionTrail;

typedef struct {
    void *handle;
    PositionTrail *trail;
} PositionTrailTask;

extern void total_annihilation_orb_trail_task(PositionTrailTask *);

#endif
