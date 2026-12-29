#ifndef FFX_09526_JECHT_BEAM_H
#define FFX_09526_JECHT_BEAM_H

#include "shared/ego/task_and_control_init.h"

/* Matrix that spans two points, see EgoMovMat_init. */
typedef struct BeamSpan {
    EgoStdMat base;             /* 0x000 */
    float blend;                /* 0x150 */
    EgoVec *end;                /* 0x154 */
    u8 pad158[8];
} BeamSpan;

typedef struct BeamSpanInit {
    BeamSpan *span;
    EgoNode *parent;
    EgoVec *start;
    EgoVec *scale;
    EgoVec *end;
} BeamSpanInit;

/* Plays the motion of the caster. */
typedef struct BeamMotion {
    EgoTask task;
    u32 state;                  /* 0x18 20000: at the end */
    u8 pad1C[0x14];
    int frames;                 /* 0x30 */
    int timer;                  /* 0x34 */
    u8 pad38[4];
    EgoChr *caster;             /* 0x3C */
} BeamMotion;

extern void EgoMovMat_init(BeamSpanInit *);
extern void jecht_beam_motion_start(BeamMotion *, EgoChr *);

#endif
