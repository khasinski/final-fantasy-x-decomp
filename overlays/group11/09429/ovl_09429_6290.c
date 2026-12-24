#include "attached_particle.h"
#include "ffx/types.h"

#include "ovl_resident.h"
#include "externs.h"
extern AttachedParticle *g_attached_particle_pool;
extern ShapeDrawParams g_shape_draw_work;

extern void effect_copy_screen_camera_mtx(void *, void *);
extern void effect_target_get_bone_pos(int, int, float *, float *);
extern void *op_shape_draw(void *, ShapeDrawParams *);

void attached_particle_pool_update(P8Task *task)
{
    float m0[16];
    float m1[16];
    float m2[16];
    float m3[16];
    float m4[16];
    float v140[4];
    AttachedParticle *p;
    ShapeDrawParams *ctx;
    int i;
    int count;

    p = g_attached_particle_pool;
    count = 0;
    effect_copy_screen_camera_mtx(m1, m2);
    ctx = &g_shape_draw_work;
    ctx->matrix = m3;
    sceVu0UnitMatrix(m0);

    for (i = 0; i < g_attached_particle_pool_size; i++, p++) {
        float scale;
        float *angp;
        float ang;
        ShapePlayer *anim;
        ShapeAnimation *adata;
        ShapeFrame *fr;
        int flag;

        if (p->active == 0) {
            continue;
        }
        count++;
        if (p->delay > 0) {
            p->delay--;
            continue;
        }
        scale = p->baseScale;
        if (p->growFrames > 0) {
            float t = (float)p->scaleFrame / (float)p->growFrames;
            float s = p->scaleFactor * (1.0f - t) + t;
            p->scaleFrame++;
            scale *= s;
            if (p->scaleFrame > p->growFrames) {
                p->growFrames = 0;
                p->scaleFrame = 0;
            }
        } else if (p->holdFrames > 0) {
            p->scaleFrame++;
            if (p->scaleFrame > p->holdFrames) {
                p->holdFrames = 0;
                p->scaleFrame = 0;
            }
        } else if (p->shrinkFrames > 0) {
            float f20 = p->scaleFactor;
            float t = (float)p->scaleFrame / (float)p->shrinkFrames;
            float s = (1.0f - t) + f20 * t;
            p->scaleFrame++;
            scale *= s;
            if (p->scaleFrame > p->shrinkFrames) {
                p->shrinkFrames = 0;
            }
        } else {
            scale *= p->scaleFactor;
        }

        m0[10] = scale;
        m0[5] = scale;
        m0[0] = scale;

        {
            float d = p->angularVelocity;
            angp = &p->angle;
            ang = *angp + d;
            if (ang > 3.1415927f) {
                ang -= 6.2831855f;
            } else if (ang < -3.1415927f) {
                ang += 6.2831855f;
            }
            *angp = ang;
        }

        sceVu0RotMatrixZ(m3, m0, p->angle);
        effect_target_get_bone_pos(p->target, p->joint, (p->flags & 2) ? p->offset : 0, v140);
        sceVu0ApplyMatrix(&m3[12], m2, v140);

        ctx->secondMatrix = 0;
        if (p->flags & 1) {
            sceVu0CopyMatrix(m4, m3);
            m4[14] += p->zOffset;
            sceVu0MulMatrix(m4, m1, m4);
            ctx->secondMatrix = m4;
        }
        sceVu0MulMatrix(m3, m1, m3);

        if (p->colorDuration > 0) {
            int t = p->colorFrame;
            if (t < 0) t = -t;
            ctx->color.channel[0] = ShapeChannel(&p->startColor, &p->endColor, 0, t, p->colorDuration);
            ctx->color.channel[1] = ShapeChannel(&p->startColor, &p->endColor, 1, t, p->colorDuration);
            ctx->color.channel[2] = ShapeChannel(&p->startColor, &p->endColor, 2, t, p->colorDuration);
            ctx->color.channel[3] = ShapeChannel(&p->startColor, &p->endColor, 3, t, p->colorDuration);
            if (++p->colorFrame > p->colorDuration) {
                p->colorDuration = 0;
            }
        } else {
            ctx->color.word = p->endColor.packed;
        }

        anim = &p->animation;
        adata = anim->data;
        fr = ShapePlayerTick(anim);

        if (p->life >= 0) {
            flag = 1;
        } else {
            flag = p->animation.playing;
        }
        if (flag == 1) {
            ctx->packet = op_shape_draw((u8 *)adata + fr->offset, ctx);
        } else {
            p->life = 1;
        }

        if (p->life > 0) {
            if (--p->life == 0) {
                p->active = 0;
            }
        }
    }
    g_active_particle_count = count;
}
