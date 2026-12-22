#include "animated_particle.h"

void *ANIM_PART_POOL_EXT_DRAW_ANIM(ParticleAnimation *, ShapeDrawParams *, void *, float);
void ANIM_PART_POOL_EXT_SPAWN_ONE(AnimatedParticle *, ShapeAnimation *);
void ANIM_PART_POOL_EXT_RESET_ONE(AnimatedParticle *);
int ANIM_PART_POOL_EXT_STEP_ONE(AnimatedParticle *);

void ANIM_PART_POOL_FN_SET_ALPHA(AnimatedParticle *p, float alpha)
{
    p->anim.alpha = alpha;
}

void ANIM_PART_POOL_FN_INIT(AnimatedParticlePool *p, AnimatedParticle *items, int n)
{
    int i;
    func_002EF0D0(p, 0, sizeof(*p));
    p->count = n;
    p->items = items;
    p->gravity_on = 0;
    p->drag_on = 0;
    p->matrix_on = 0;
    for (i = 0; i < n; i++, items++) {
        ANIM_PART_POOL_EXT_RESET_ONE(items);
    }
}

void ANIM_PART_POOL_FN_UPDATE(AnimatedParticlePool *p)
{
    int i;
    AnimatedParticle *q;
    q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active != 0) {
            if (ANIM_PART_POOL_EXT_STEP_ONE(q) == 0) {
                ANIM_PART_POOL_EXT_RESET_ONE(q);
            } else {
                ApplyParticleForces(p, q);
            }
        }
    }
}

AnimatedParticle *ANIM_PART_POOL_FN_ALLOC(AnimatedParticlePool *p, ShapeAnimation *a)
{
    int i;
    AnimatedParticle *q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active == 0) {
            ANIM_PART_POOL_EXT_SPAWN_ONE(q, a);
            return q;
        }
    }
    return 0;
}

void *ANIM_PART_POOL_FN_DRAW(AnimatedParticlePool *p, ShapeDrawParams *draw, void *packet, float depth)
{
    int i;
    AnimatedParticle *q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active != 0) {
            UpdateParticlePosition(p, q);
            packet = ANIM_PART_POOL_EXT_DRAW_ANIM(&q->anim, draw, packet, depth);
        }
    }
    return packet;
}

void ANIM_PART_POOL_FN_SET_FORCES(AnimatedParticlePool *p, float *matrix, float gravity, float drag)
{
    if (gravity != 0.0f) {
        p->gravity_on = 1;
        p->gravity = gravity;
    } else {
        p->gravity_on = 0;
    }
    if (drag != 0.0f) {
        p->drag_on = 1;
        p->drag = drag;
    } else {
        p->drag_on = 0;
    }
    if (matrix != 0) {
        p->matrix_on = 1;
        sceVu0CopyMatrix(p->matrix, matrix);
    } else {
        p->matrix_on = 0;
    }
}

int ANIM_PART_POOL_FN_COUNT_ACTIVE(AnimatedParticlePool *p)
{
    int i;
    int n = 0;
    AnimatedParticle *q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active != 0) {
            n++;
        }
    }
    return n;
}
