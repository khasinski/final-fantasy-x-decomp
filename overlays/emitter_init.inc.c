#include "blur_track.h"
#include "color_track.h"
#include "vu0.h"

typedef union {
    float v[4];
    u_long128 quad;
} Vector;

typedef struct {
    u8 pad[BASIS_OFFSET];
    Vector basis[3];
    u8 beforePosition[POSITION_OFFSET - BASIS_OFFSET - 3 * sizeof(Vector)];
    Vector position;
    u8 beforeDestination[DESTINATION_OFFSET - POSITION_OFFSET - sizeof(Vector)];
    Vector destination;
    Vector source;
    u8 beforeColorTrack[0xA0];
    ColorTrack emitter;
    BlurTrack blur;
    u8 beforeAngle[0x8C];
    float angle;
} Effect;

extern Effect *EFFECT_STATE;
extern void APPLY_OFFSET(float *, float *, float *);
extern void SET_EMITTER(ColorTrack *, int);
extern void SET_TIMER(BlurTrack *, int);

/* Scale all four components of a basis vector in place. */
#define SCALE_BASIS(p, factor) \
    VU0_SCALE_XYZW_VF1_INPLACE(p, factor)

void INIT_EMITTER(void)
{
    float angle[4], offset[4];
    Effect *s = EFFECT_STATE;
    Vector *dst = &s->position;
    Vector *src = &s->source;
    ColorTrack *emitter;
    BlurTrack *blur;
    float y, delta;
    int end;
    int start;

    MMI_COPY_VEC_A3(&dst->quad, &src->quad);
    angle[0] = 0.0f;
    angle[1] = s->angle;
    angle[2] = 0.0f;
    angle[3] = 0.0f;
    offset[0] = -20.0f;
    offset[2] = -20.0f;
    offset[1] = 0.0f;
    offset[3] = 1.0f;
    APPLY_OFFSET(angle, dst->v, offset);

    emitter = &s->emitter;
    emitter->end[3] = 128;
    emitter->delay = 150;
    emitter->blend = 68;
    emitter->start[0] = emitter->start[1] = emitter->start[2] = emitter->start[3] = 0;
    emitter->end[0] = 0;
    emitter->end[1] = 0;
    emitter->end[2] = 0;
    emitter->fix = 0;
    SET_EMITTER(emitter, 11);

    SCALE_BASIS(&s->basis[0], 0.7f);
    SCALE_BASIS(&s->basis[1], 0.7f);
    SCALE_BASIS(&s->basis[2], 0.7f);

    y = s->position.v[1];
    blur = &s->blur;
    delta = 10.0f;
    start = 50;
    ClearBlurCallback(blur);
    end = 100;
    y -= delta;
    blur->start = start;
    blur->end = end;
    blur->delay = 0;
    s->destination.v[1] = y;
    SET_TIMER(blur, 158);
}
