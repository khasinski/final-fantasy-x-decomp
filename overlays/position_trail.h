#ifndef FFX_OVERLAY_POSITION_TRAIL_H
#define FFX_OVERLAY_POSITION_TRAIL_H

#include "shared/ego/effect_scheduler.h"
#include "shared/ego/ego.h"

/* 09431:1B880 constructs this effect and registers 1B290 as its update. */
typedef struct {
    EgoTask task;
    u32 state;
    int pad1C, frame;
    u8 *animation;
    EgoStdMat *source;
    u8 pad2C[4];
    float history[4][4];
    EgoVec position, scale;
    EgoIVec rotation;
    EgoStdMat transform;
    EgoNdPart part;
} PositionTrail;

extern void total_annihilation_orb_trail_task(EgoTaskCall *);

#endif
