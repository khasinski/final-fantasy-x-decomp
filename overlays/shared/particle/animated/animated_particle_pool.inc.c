#include "animated_particle.h"

void *ANIM_PART_POOL_EXT_DRAW_ANIM(ParticleAnimation *, ShapeDrawParams *, void *, float);
void ANIM_PART_POOL_EXT_SPAWN_ONE(AnimatedParticle *, ShapeAnimation *);
void ANIM_PART_POOL_EXT_RESET_ONE(AnimatedParticle *);
int ANIM_PART_POOL_EXT_STEP_ONE(AnimatedParticle *);

void ANIM_PART_POOL_FN_SET_ALPHA(AnimatedParticle *particle, float alpha)
{
    particle->anim.alpha = alpha;
}

void ANIM_PART_POOL_FN_INIT(AnimatedParticlePool *pool, AnimatedParticle *items, int n)
{
    int i;
    memset(pool, 0, sizeof(*pool));
    pool->count = n;
    pool->items = items;
    pool->gravity_on = 0;
    pool->drag_on = 0;
    pool->matrix_on = 0;
    for (i = 0; i < n; i++, items++) {
        ANIM_PART_POOL_EXT_RESET_ONE(items);
    }
}

void ANIM_PART_POOL_FN_UPDATE(AnimatedParticlePool *pool)
{
    int i;
    AnimatedParticle *q;
    q = pool->items;
    for (i = 0; i < pool->count; i++, q++) {
        if (q->active != 0) {
            if (ANIM_PART_POOL_EXT_STEP_ONE(q) == 0) {
                ANIM_PART_POOL_EXT_RESET_ONE(q);
            } else {
                ApplyParticleForces(pool, q);
            }
        }
    }
}

AnimatedParticle *ANIM_PART_POOL_FN_ALLOC(AnimatedParticlePool *pool, ShapeAnimation *shape)
{
    int i;
    AnimatedParticle *q = pool->items;
    for (i = 0; i < pool->count; i++, q++) {
        if (q->active == 0) {
            ANIM_PART_POOL_EXT_SPAWN_ONE(q, shape);
            return q;
        }
    }
    return 0;
}

void *ANIM_PART_POOL_FN_DRAW(AnimatedParticlePool *pool, ShapeDrawParams *draw, void *packet, float depth)
{
    int i;
    AnimatedParticle *q = pool->items;
    for (i = 0; i < pool->count; i++, q++) {
        if (q->active != 0) {
            UpdateParticlePosition(pool, q);
            packet = ANIM_PART_POOL_EXT_DRAW_ANIM(&q->anim, draw, packet, depth);
        }
    }
    return packet;
}

void ANIM_PART_POOL_FN_SET_FORCES(AnimatedParticlePool *pool, float gravity, float drag, float *matrix)
{
    if (gravity != 0.0f) {
        pool->gravity_on = 1;
        pool->gravity = gravity;
    } else {
        pool->gravity_on = 0;
    }
    if (drag != 0.0f) {
        pool->drag_on = 1;
        pool->drag = drag;
    } else {
        pool->drag_on = 0;
    }
    if (matrix != 0) {
        pool->matrix_on = 1;
        sceVu0CopyMatrix(pool->matrix, matrix);
    } else {
        pool->matrix_on = 0;
    }
}

int ANIM_PART_POOL_FN_COUNT_ACTIVE(AnimatedParticlePool *pool)
{
    int i;
    int n = 0;
    AnimatedParticle *q = pool->items;
    for (i = 0; i < pool->count; i++, q++) {
        if (q->active != 0) {
            n++;
        }
    }
    return n;
}
