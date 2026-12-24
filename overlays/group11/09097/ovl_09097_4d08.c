#include "ffx/types.h"
#include "../../animated_particle_slot.h"
#include "vu0.h"

#include "ovl_resident.h"
typedef float Mtx44[4][4];

extern AnimatedParticleSlot *g_animated_particle_pool;
extern s32 g_animated_particle_pool_size;
extern s32 g_active_particle_count;
extern ShapeDrawParams g_shape_draw_work;

void effect_copy_screen_camera_mtx(Mtx44 m1, Mtx44 m2);
void *op_shape_draw(void *p, ShapeDrawParams *ctx);

static inline void add_rot(float *r, float d)
{
    float v = *r + d;
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    *r = v;
}

void animated_particle_pool_update(void)
{
    Mtx44 mtx0;
    Mtx44 mtx1;
    Mtx44 mtx2;
    Mtx44 mtx3;
    Mtx44 mtx4;
    AnimatedParticleSlot *p;
    ShapeDrawParams *ctx;
    s32 i;
    s32 active;

    if (Sg_GetPause() != 0) {
        return;
    }

    p = g_animated_particle_pool;
    effect_copy_screen_camera_mtx(mtx1, mtx2);
    ctx = &g_shape_draw_work;
    ctx->matrix = mtx3;
    sceVu0UnitMatrix(mtx0);

    active = 0;
    for (i = 0; i < g_animated_particle_pool_size; i++, p++) {
        float sc;
        float rot;
        ShapePlayer *anim;
        ShapeAnimation *data;
        ShapeFrame *entry;
        s16 prevFrame;

        if (!p->active) {
            continue;
        }
        active++;
        if (p->delay > 0) {
            p->delay--;
            continue;
        }

        if (p->flags & 2) {
            sceVu0ScaleVectorXYZ(p->acceleration, p->acceleration, p->accelerationScale);
        }

        VU0_ADD_XYZ_INPLACE(p->velocity, p->acceleration);

        VU0_ADD_XYZ_INPLACE(p->pos, p->velocity);

        sc = p->baseScale;
        if (p->scaleDuration > 0) {
            float s1 = p->scaleFactor;
            float t = (float)p->scaleFrame / (float)p->scaleDuration;
            p->scaleFrame++;
            sc *= (1.0f - t) + s1 * t;
            if (p->scaleFrame > p->scaleDuration) {
                p->scaleDuration = 0;
            }
        } else {
            sc *= p->scaleFactor;
        }
        mtx0[2][2] = sc;
        mtx0[1][1] = sc;
        mtx0[0][0] = sc;

        add_rot(&p->angle, p->angularVelocity);

        sceVu0RotMatrixZ(mtx3, mtx0, p->angle);
        sceVu0ApplyMatrix(mtx3[3], mtx2, p->pos);

        ctx->secondMatrix = 0;
        if (p->flags & 1) {
            sceVu0CopyMatrix(mtx4, mtx3);
            mtx4[3][2] += p->zOffset;
            sceVu0MulMatrix(mtx4, mtx1, mtx4);
            ctx->secondMatrix = mtx4;
        }
        sceVu0MulMatrix(mtx3, mtx1, mtx3);

        if (p->colorDuration > 0) {
            s32 cur = p->colorFrame;
            if (cur < 0) {
                cur = -cur;
            }
            ctx->color.channel[0] = ShapeChannel(&p->startColor, &p->endColor, 0, cur, p->colorDuration);
            ctx->color.channel[1] = ShapeChannel(&p->startColor, &p->endColor, 1, cur, p->colorDuration);
            ctx->color.channel[2] = ShapeChannel(&p->startColor, &p->endColor, 2, cur, p->colorDuration);
            ctx->color.channel[3] = ShapeChannel(&p->startColor, &p->endColor, 3, cur, p->colorDuration);
            if (++p->colorFrame > p->colorDuration) {
                p->colorDuration = 0;
            }
        } else {
            ctx->color.word = p->endColor.packed;
        }

        anim = &p->animation;
        data = anim->data;
        entry = ShapePlayerTick(anim);
        {
            s32 draw = 1;
            if (p->life < 0) {
                draw = p->animation.playing;
            }
            if (draw == 1) {
                ctx->packet = op_shape_draw((u8 *)data + entry->offset, ctx);
            } else {
                p->life = 1;
            }
        }
        if (p->life > 0) {
            if (--p->life == 0) {
                p->active = 0;
            }
        }
    }

    g_active_particle_count = active;
}
