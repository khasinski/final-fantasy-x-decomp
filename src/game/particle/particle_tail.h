#ifndef PARTICLE_TAIL_H
#define PARTICLE_TAIL_H

#include "ffx/particle_light.h"

/* The two matrices hold the source basis and the projected copy.
 * The point vectors also serve as scratch space during color setup. */
typedef struct TailDrawWork {
    Vec4 basis[4], projected[4];
    Vec4 current, previous, delta, next;
    Vec4 tmp;
    Vec4 color, colorStep;
    ShapeDrawWork shape;
} TailDrawWork;

/* Color channels wrap at 16 bits. Drawing interprets the result as signed. */
typedef struct TailColors {
    u16 start[4], end[4];
    u16 startVelocity[4], startAcceleration[4];
    u16 endVelocity[4], endAcceleration[4];
} TailColors;

enum {
    TAIL_POINTS = 28,
    TAIL_HAZE_POINTS = 27
};

typedef struct TailWork {
    TailColors colors;
    Vec4 points[TAIL_POINTS];
    s32 time;
    s16 unk1F4;
    u16 seed;
    u8 index;
} TailWork;

typedef struct TailHazeWork {
    TailColors colors;
    Vec4 points[TAIL_HAZE_POINTS];
    ParticleFadeWork offset;
    s32 time;
    s16 unk1F0;
    u16 seed;
    u8 index;
} TailHazeWork;

/* Initialization clears each RGBA vector in a single 64-bit store. */
typedef union TailStorage {
    TailWork trail;
    TailHazeWork haze;
    u64 colorGroups[6];
} TailStorage;

typedef struct TailKey {
    s32 frame;
    u32 animation;
    s32 rate;
    float startScale, endScale, scaleVariation, spacing;
    u8 count, drawFirst;
    u16 randomRoll;
    TailColors delta;
} TailKey;

typedef struct TailMatrixKey {
    TailKey tail;
    u8 enable800, enable400, useSlot3;
} TailMatrixKey;

typedef struct TailHazeKey {
    s32 frame;
    u32 animation;
    s32 rate;
    float startScale, endScale, scaleVariation, spacing;
    ParticleFadeWork offset;
    float width, height;
    TailColors delta;
    u8 count, drawFirst, randomRoll, bufferOffset, flags;
} TailHazeKey;

/* Scratch allocation shared by the two shape renderers. */
typedef struct TailBuf {
    Vec4 view[4];
    Vec4 proj[4];
    Vec4 ax[2];
    u8 padA0[0x20];
    Vec4 out[4];
    Vec4 save[3];
    u8 reserved[0x50];
} TailBuf;

extern float eff_sin_t[];

/* DEBT(CAST): integer row addresses keep the original reload of the
 * captured buffer pointer after each quadword store. */
#define TAIL_COPY_MATRIX(rows, source) { \
    *(u_long128 *)(uptr)&(rows)[0] = ((u_long128 *)(source))[0]; \
    *(u_long128 *)(uptr)&(rows)[1] = ((u_long128 *)(source))[1]; \
    *(u_long128 *)(uptr)&(rows)[2] = ((u_long128 *)(source))[2]; \
    *(u_long128 *)(uptr)&(rows)[3] = ((u_long128 *)(source))[3]; \
}

static inline void tailClearColors(TailStorage *w)
{
    w->colorGroups[0] = 0;
    w->colorGroups[1] = 0;
    w->colorGroups[2] = 0;
    w->colorGroups[3] = 0;
    w->colorGroups[4] = 0;
    w->colorGroups[5] = 0;
}

static inline void tailApplyDelta(TailWork *w, const TailKey *key)
{
    w->colors.start[0] += key->delta.start[0];
    w->colors.start[1] += key->delta.start[1];
    w->colors.start[2] += key->delta.start[2];
    w->colors.start[3] += key->delta.start[3];
    w->colors.startVelocity[0] += key->delta.startVelocity[0];
    w->colors.startVelocity[1] += key->delta.startVelocity[1];
    w->colors.startVelocity[2] += key->delta.startVelocity[2];
    w->colors.startVelocity[3] += key->delta.startVelocity[3];
    w->colors.startAcceleration[0] += key->delta.startAcceleration[0];
    w->colors.startAcceleration[1] += key->delta.startAcceleration[1];
    w->colors.startAcceleration[2] += key->delta.startAcceleration[2];
    w->colors.startAcceleration[3] += key->delta.startAcceleration[3];
    w->colors.end[0] += key->delta.end[0];
    w->colors.end[1] += key->delta.end[1];
    w->colors.end[2] += key->delta.end[2];
    w->colors.end[3] += key->delta.end[3];
    w->colors.endVelocity[0] += key->delta.endVelocity[0];
    w->colors.endVelocity[1] += key->delta.endVelocity[1];
    w->colors.endVelocity[2] += key->delta.endVelocity[2];
    w->colors.endVelocity[3] += key->delta.endVelocity[3];
    w->colors.endAcceleration[0] += key->delta.endAcceleration[0];
    w->colors.endAcceleration[1] += key->delta.endAcceleration[1];
    w->colors.endAcceleration[2] += key->delta.endAcceleration[2];
    w->colors.endAcceleration[3] += key->delta.endAcceleration[3];
}

static inline void tailReset(TailStorage *w, int randomize)
{
    w->trail.index = 0;
    w->trail.unk1F4 = 0;
    w->trail.time = 0;
    if (randomize) {
        w->trail.seed = func_002EFD78();
    }
    tailClearColors(w);
}

static inline void tailRecordPoint(ScriptWork *base, TailWork *work)
{
    if (base->frameTime == 0) {
        Vec4 initial;
        Vec4 *p = work->points;
        int i;

        sceVu0CopyVector(&initial, &base->position.vector);
        initial.w = 1.0f;
        for (i = TAIL_POINTS; i > 0; i--, p++) {
            sceVu0CopyVector(p, &initial);
        }
    }
    if (work->index == 0) {
        work->index = TAIL_POINTS;
    }
    work->index--;
    KeVu0CopyVecXYZ(&work->points[work->index], &base->position.vector);
}

/* Matrix and haze trails apply acceleration before adding velocity.
 * The basic trail adds the previous velocity first. */
enum TailColorOrder {
    TAIL_COLOR_FIRST,
    TAIL_ACCELERATION_FIRST
};

static inline void tailStepChannel(u16 *value, u16 *velocity, u16 *acceleration, enum TailColorOrder order)
{
    if (order == TAIL_ACCELERATION_FIRST) {
        *velocity += *acceleration;
        *value += *velocity;
    } else {
        *value += *velocity;
        *velocity += *acceleration;
    }
}

static inline void tailStepColors(TailColors *c, enum TailColorOrder order)
{
    tailStepChannel(&c->start[0], &c->startVelocity[0], &c->startAcceleration[0], order);
    tailStepChannel(&c->start[1], &c->startVelocity[1], &c->startAcceleration[1], order);
    tailStepChannel(&c->start[2], &c->startVelocity[2], &c->startAcceleration[2], order);
    tailStepChannel(&c->start[3], &c->startVelocity[3], &c->startAcceleration[3], order);
    tailStepChannel(&c->end[0], &c->endVelocity[0], &c->endAcceleration[0], order);
    tailStepChannel(&c->end[1], &c->endVelocity[1], &c->endAcceleration[1], order);
    tailStepChannel(&c->end[2], &c->endVelocity[2], &c->endAcceleration[2], order);
    tailStepChannel(&c->end[3], &c->endVelocity[3], &c->endAcceleration[3], order);
}

#endif
