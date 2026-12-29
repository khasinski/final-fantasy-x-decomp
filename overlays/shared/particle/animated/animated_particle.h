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

void *memset(void *, int, int);
void *op_shape_draw(void *, ShapeDrawParams *);
void sceVu0CopyMatrix(void *, void *);
void sceVu0CopyVector(void *, void *);
void sceVu0ApplyMatrix(void *, void *, void *);
double sqrt(double);

/* DEBT(CAST): The signed displacement must be the first addend on EE. */
static inline void *ParticleFrameImage(ShapeAnimation *data, int offset)
{
    return (void *)(offset + (uptr)data);
}

static inline void InitParticleAnimation(ParticleAnimation *animation, ShapeAnimation *data)
{
    memset(animation, 0, sizeof(*animation));
    animation->data = data;
    animation->frame = data->frames;
    animation->image = ParticleFrameImage(data, data->frames[0].offset);
    animation->timer = data->frames[0].duration;
    animation->pos[0] = 0.0f;
    animation->pos[1] = 0.0f;
    animation->pos[2] = 0.0f;
    animation->pos[3] = 1.0f;
    animation->scale = 1.0f;
    animation->r = animation->g = animation->b = 128;
    animation->alpha = 1.0f;
}

static inline void ResetParticleMotion(AnimatedParticle *particle)
{
    particle->pos[0] = 0.0f;
    particle->pos[1] = 0.0f;
    particle->pos[2] = 0.0f;
    particle->pos[3] = 1.0f;
    particle->velocity[0] = 0.0f;
    particle->velocity[1] = 0.0f;
    particle->velocity[2] = 0.0f;
    particle->velocity[3] = 0.0f;
}

/* Subtract drag from speed without reversing the direction of travel. */
static inline void ApplyParticleForces(AnimatedParticlePool *pool, AnimatedParticle *particle)
{
    float len;
    float speed;


    if (pool->gravity_on) {
        particle->velocity[1] += pool->gravity;
    }
    if (pool->drag_on) {
        double squared = particle->velocity[0] * particle->velocity[0] +
                         particle->velocity[1] * particle->velocity[1] +
                         particle->velocity[2] * particle->velocity[2];

        len = sqrt(squared);
        if (len != 0.0f) {
            speed = len - pool->drag;
            if (speed < 0.0f) {
                speed = 0.0f;
            }
            speed /= len;
            particle->velocity[0] *= speed;
            particle->velocity[1] *= speed;
            particle->velocity[2] *= speed;
        }
    }
}

static inline void UpdateParticlePosition(AnimatedParticlePool *pool, AnimatedParticle *particle)
{
    float pos[4];

    if (pool->matrix_on == 0) {
        sceVu0CopyVector(particle->anim.pos, particle->pos);
    } else {
        sceVu0ApplyMatrix(pos, pool->matrix, particle->pos);
        sceVu0CopyVector(particle->anim.pos, pos);
    }
}

#endif
