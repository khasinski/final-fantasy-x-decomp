#include "shared/draw/blur/blur_track.h"
#include "shared/color/color_track.h"
#include "shared/battle/effect_types.h"
#include "vu0.h"

/* The includer names the type of its work area in EFFECT_WORK (YojimboWork). Without it the parts that are used here are placed by offsets. */
#ifndef EFFECT_WORK
#define EFFECT_WORK Effect
typedef struct {
    u8 pad[BASIS_OFFSET];
    P8Mtx gateMatrix;
    u8 beforePosition[POSITION_OFFSET - BASIS_OFFSET - sizeof(P8Mtx)];
    P8Vec casterPosition;
    u8 beforeDestination[DESTINATION_OFFSET - POSITION_OFFSET - sizeof(P8Vec)];
    P8Vec gatePosition;
    P8Vec origin;
    ColorTrack flash;
    ColorTrack gateFlash;
    BlurTrack blur;
    u8 beforeAngle[0x8C];
    float yaw;
} Effect;
extern Effect *EFFECT_STATE;
#endif

extern void APPLY_OFFSET(float *, float *, float *);
extern void SET_EMITTER(ColorTrack *, int);
extern void SET_TIMER(BlurTrack *, int);

/* Scale all four components of a basis vector in place. */
#define SCALE_BASIS(p, factor) \
    VU0_SCALE_XYZW_VF1_INPLACE(p, factor)

void INIT_EMITTER(void)
{
    float angle[4], offset[4];
    EFFECT_WORK *w = EFFECT_STATE;
    P8Vec *position = &w->casterPosition;
    P8Vec *origin = &w->origin;
    ColorTrack *flash;
    BlurTrack *blur;
    float y, delta;
    int end;
    int start;

    MMI_COPY_VEC_A3(&position->q, &origin->q);
    angle[0] = 0.0f;
    angle[1] = w->yaw;
    angle[2] = 0.0f;
    angle[3] = 0.0f;
    offset[0] = -20.0f;
    offset[2] = -20.0f;
    offset[1] = 0.0f;
    offset[3] = 1.0f;
    APPLY_OFFSET(angle, position->f, offset);

    flash = &w->gateFlash;
    flash->end[3] = 128;
    flash->delay = 150;
    flash->blend = 68;
    flash->start[0] = flash->start[1] = flash->start[2] = flash->start[3] = 0;
    flash->end[0] = 0;
    flash->end[1] = 0;
    flash->end[2] = 0;
    flash->fix = 0;
    SET_EMITTER(flash, 11);

    SCALE_BASIS(&w->gateMatrix.r[0], 0.7f);
    SCALE_BASIS(&w->gateMatrix.r[1], 0.7f);
    SCALE_BASIS(&w->gateMatrix.r[2], 0.7f);

    y = w->casterPosition.f[1];
    blur = &w->blur;
    delta = 10.0f;
    start = 50;
    ClearBlurCallback(blur);
    end = 100;
    y -= delta;
    blur->start = start;
    blur->end = end;
    blur->delay = 0;
    w->gatePosition.f[1] = y;
    SET_TIMER(blur, 158);
}
