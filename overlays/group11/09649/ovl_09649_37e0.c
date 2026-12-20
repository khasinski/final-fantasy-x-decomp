#include "animated_particle_slot.h"
#include "model_particle_scene.h"

#include "ovl_resident.h"
#include "vu0.h"
static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

extern ParticleScene9649 *D_01B0B1F8;
extern u8 D_01B10960[];

extern void func_01B046E0(float *);
extern AnimatedParticleSlot *func_01B0A788(void);
extern void func_01B07D80(ShapePlayer *, ShapeAnimation *);

void func_01B037E0(void) {
    float mat[4][4];
    float v0[4];
    float v1[4];
    float v2[4];
    ParticleScene9649 *scene = D_01B0B1F8;
    s32 i;

    v2[0] = 0.0f;
    v2[1] = 0.0f;
    v2[3] = 1.0f;
    func_01B046E0(v0);
    v0[1] = 0.0f;

    for (i = 0; i < 3; i++) {
        AnimatedParticleSlot *p = func_01B0A788();
        if (p == 0) {
            break;
        }
        {
            ShapeAnimation *animation = func_002B49A0(D_01B10960, 9, 1);
            func_01B07D80(&p->animation, animation);
        }
        func_002DD128(mat);
        func_002DD318(mat, mat, func_002B3DB0(3.1415927f));
        v2[2] = func_002B3DB0(100.0f) + func_002B3DB0(50.0f);
        func_002DCE08(v1, mat, v2);
        copy_vec(p->pos, v0);
        p->pos[0] += func_002B3DB0(50.0f);
        p->pos[1] = scene->origin[1] - func_002B3DF8(10.0f) + 30.0f - 50.0f;
        p->pos[2] += func_002B3DB0(50.0f);
        p->velocity[0] = v1[0] * 0.005f + func_002B3DB0(0.1f);
        p->velocity[1] = func_002B3DF8(1.0f);
        p->velocity[2] = v1[2] * 0.005f + func_002B3DB0(0.1f);
        p->angle = func_002B3DB0(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.01f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (func_002B3DB0(0.2f) + 1.0f) * 0.1f;
        p->delay = 0;
        p->scaleFactor = 0.0f;
        p->scaleFrame = 0;
        p->colorDuration = 0;
        p->scaleDuration = 98;
        p->life = 98;

        p = func_01B0A788();
        if (p == 0) {
            break;
        }
        {
            ShapeAnimation *animation = func_002B49A0(D_01B10960, 9, 0);
            func_01B07D80(&p->animation, animation);
        }
        func_002DD128(mat);
        func_002DD318(mat, mat, func_002B3DB0(3.1415927f));
        v2[2] = func_002B3DB0(100.0f) + func_002B3DB0(50.0f);
        func_002DCE08(v1, mat, v2);
        copy_vec(p->pos, v0);
        p->pos[0] += func_002B3DB0(50.0f);
        p->pos[1] = scene->origin[1] - func_002B3DF8(10.0f) + 30.0f - 50.0f;
        p->pos[2] += func_002B3DB0(50.0f);
        p->velocity[0] = v1[0] * 0.01f + func_002B3DB0(0.3f);
        p->velocity[1] = func_002B3DB0(0.15f);
        p->velocity[2] = v1[2] * 0.01f + func_002B3DB0(0.3f);
        p->angle = func_002B3DB0(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.035f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (func_002B3DB0(0.4f) + 1.0f) * 0.02f;
        p->colorDuration = 0;
        p->delay = 0;
        {
            s32 c40;
            /* DEBT(REG): Keep c80 in $3 for the lifetime store. */
            register s32 c80 __asm__("$3") = 80;
            p->life = c80;
            c40 = 40;
            p->endColor.rgba[0] = c40;
            p->endColor.rgba[1] = c40;
            p->endColor.rgba[2] = c40;
        }
        p->angularVelocity = func_002B3DB0(0.62831855f);
    }
}
