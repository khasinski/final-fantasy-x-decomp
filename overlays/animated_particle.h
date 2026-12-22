#ifndef FFX_ANIMATED_PARTICLE_H
#define FFX_ANIMATED_PARTICLE_H

#include "ffx/types.h"

/* The draw step advances the current frame in units of 0x200 ticks. */
typedef struct {
    ShapeAnimation *data;
    ShapeFrame *frame;
    s16 index;
    u8 pad0A[2];
    void *image;
    s16 timer;
    u8 pad12[14];
    float pos[4];
    float scale;
    float rotation;
    int r, g, b;
    float alpha;
    u8 pad48[8];
} ParticleAnimation;

typedef struct {
    int active;
    u8 pad04[12];
    float pos[4];
    float velocity[4];
    int life, remaining, flags;
    u8 pad3C[4];
    ParticleAnimation anim;
    int color0[4], color1[4];
    float scale0, scale1;
    u8 padB8[8];
} AnimatedParticle;

typedef struct {
    int count;
    AnimatedParticle *items;
    u8 pad08[8];
    int gravity_on;
    float gravity;
    int drag_on;
    float drag;
    int matrix_on;
    u8 pad24[12];
    float matrix[16];
} AnimatedParticlePool;

void *func_002EF0D0(void *, int, int);
void *op_shape_draw(void *, ShapeDrawParams *);
void sceVu0CopyMatrix(void *, void *);
void sceVu0CopyVector(void *, void *);
void sceVu0ApplyMatrix(void *, void *, void *);
double func_002ED038(float);
double func_002E9290(double);
float func_002EC440(double);

/* DEBT(CAST): The signed displacement must be the first addend on EE. */
static inline void *ParticleFrameImage(ShapeAnimation *data, int offset)
{
    return (void *)(offset + (uptr)data);
}

static inline void InitParticleAnimation(ParticleAnimation *p, ShapeAnimation *data)
{
    func_002EF0D0(p, 0, sizeof(*p));
    p->data = data;
    p->frame = data->frames;
    p->image = ParticleFrameImage(data, data->frames[0].offset);
    p->timer = data->frames[0].duration;
    p->pos[0] = 0.0f;
    p->pos[1] = 0.0f;
    p->pos[2] = 0.0f;
    p->pos[3] = 1.0f;
    p->scale = 1.0f;
    p->r = p->g = p->b = 128;
    p->alpha = 1.0f;
}

static inline void ResetParticleMotion(AnimatedParticle *p)
{
    p->pos[0] = 0.0f;
    p->pos[1] = 0.0f;
    p->pos[2] = 0.0f;
    p->pos[3] = 1.0f;
    p->velocity[0] = 0.0f;
    p->velocity[1] = 0.0f;
    p->velocity[2] = 0.0f;
    p->velocity[3] = 0.0f;
}

/* Subtract drag from speed without reversing the direction of travel. */
static inline void ApplyParticleForces(AnimatedParticlePool *pool, AnimatedParticle *p)
{
    float len;
    float speed;


    if (pool->gravity_on) {
        p->velocity[1] += pool->gravity;
    }
    if (pool->drag_on) {
        len = func_002EC440(func_002E9290(func_002ED038(
            p->velocity[0] * p->velocity[0] +
            p->velocity[1] * p->velocity[1] +
            p->velocity[2] * p->velocity[2])));
        if (len != 0.0f) {
            speed = len - pool->drag;
            if (speed < 0.0f) {
                speed = 0.0f;
            }
            speed /= len;
            p->velocity[0] *= speed;
            p->velocity[1] *= speed;
            p->velocity[2] *= speed;
        }
    }
}

static inline void UpdateParticlePosition(AnimatedParticlePool *pool, AnimatedParticle *p)
{
    float pos[4];

    if (pool->matrix_on == 0) {
        sceVu0CopyVector(p->anim.pos, p->pos);
    } else {
        sceVu0ApplyMatrix(pos, pool->matrix, p->pos);
        sceVu0CopyVector(p->anim.pos, pos);
    }
}

#endif
