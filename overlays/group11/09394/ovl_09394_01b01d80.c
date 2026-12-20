#include "animated_particle_slot.h"
#include "vu0.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad000[0xEB4];
    s32 timer;    /* 0xEB4 */
    s32 maxTimer; /* 0xEB8 */
} Work1D80;

extern Work1D80 *D_01B097A8;
extern s32 D_01B006A8[5];
extern u8 D_01B096E0[];

extern void func_01B02B18(s32, s32, s32, float *);
extern AnimatedParticleSlot *func_01B08BF8(void);
extern ShapeAnimation **func_01B05528(void *, s32);
extern void func_01B06360(ShapePlayer *, ShapeAnimation *);

void ovl_09394_01b01d80(void)
{
    float pos[4];
    Work1D80 *w = D_01B097A8;
    s32 alpha;
    s32 count;
    s32 i;
    s32 j;

    if (w->timer <= 0) {
        return;
    }

    w->timer--;
    alpha = (w->timer * 128) / w->maxTimer;
    count = (w->timer * 4) / w->maxTimer;

    for (i = 0; i < 5; i++) {
        func_01B02B18(-1, D_01B006A8[i], 0, pos);
        for (j = 0; j < count; j++) {
            AnimatedParticleSlot *p = func_01B08BF8();
            if (p == 0) {
                return;
            }
            func_01B06360(&p->animation, *func_01B05528(D_01B096E0, 3));
            MMI_COPY_VEC_A3(p->pos, pos);
            p->pos[0] += func_002B3DB0(2.0f);
            p->pos[1] += func_002B3DB0(2.0f);
            p->pos[2] += func_002B3DB0(2.0f);
            p->pos[3] = 1.0f;
            p->velocity[0] = func_002B3DB0(0.2f);
            p->velocity[1] = -(func_002B3DF8(1.0f) + 0.2f);
            p->velocity[2] = func_002B3DB0(0.2f);
            p->angle = func_002B3DB0(3.1415927f);
            p->acceleration[0] = p->velocity[0] * -0.001f;
            p->acceleration[1] = p->velocity[1] * -0.001f;
            p->acceleration[2] = p->velocity[2] * -0.001f;
            p->accelerationScale = 1.0f;
            p->baseScale = (func_002B3DB0(0.7f) + 0.8f) * 0.1f;
            p->life = 32;
            p->colorDuration = 0;
            p->endColor.rgba[3] = alpha;

            p = func_01B08BF8();
            if (p == 0) {
                return;
            }
            func_01B06360(&p->animation, *func_01B05528(D_01B096E0, 2));
            MMI_COPY_VEC_A3(p->pos, pos);
            p->pos[0] += func_002B3DB0(2.0f);
            p->pos[1] += func_002B3DB0(2.0f);
            p->pos[2] += func_002B3DB0(2.0f);
            p->pos[3] = 1.0f;
            p->velocity[0] = func_002B3DB0(0.2f);
            p->velocity[1] = -(func_002B3DF8(1.0f) + 0.2f);
            p->velocity[2] = func_002B3DB0(0.2f);
            p->angle = func_002B3DB0(3.1415927f);
            p->acceleration[0] = p->velocity[0] * -0.001f;
            p->acceleration[1] = p->velocity[1] * -0.001f;
            p->acceleration[2] = p->velocity[2] * -0.001f;
            p->accelerationScale = 1.0f;
            p->baseScale = (func_002B3DB0(0.7f) + 0.8f) * 0.1f;
            p->life = 32;
            p->colorDuration = 32;
            p->startColor.rgba[0] = 128;
            p->startColor.rgba[1] = 96;
            p->startColor.rgba[2] = 128;
            p->startColor.rgba[3] = alpha;
            p->endColor.rgba[0] = 128;
            p->endColor.rgba[1] = 96;
            p->endColor.rgba[2] = 128;
            p->endColor.rgba[3] = 0;
        }
    }
}
