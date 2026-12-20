#include "animated_particle_slot.h"
/* Shared particle emitter task (588 B, 09109 @ 0x01B007E8, 09097 @ 0x01B00900). */

#include "common.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

extern int g_5394;
extern int g_5398;

extern void fn_3458(void);
extern void fn_1318(int, int, Vec4 *);
extern AnimatedParticleSlot *fn_4b40(void);
extern void fn_4438(ShapePlayer *, ShapeAnimation *);

void ovl_09109_07e8(void)
{
    Vec4 pos;
    int i;
    int trigger;

    if (g_5328 & 0x8000) {
        fn_3458();
        return;
    }
    g_5394++;
    if (g_5394 == g_5398) {
        fn_1840(0, 0x200);
    }
    trigger = 0;
    if (g_5394 == g_5398 + 10) {
        trigger = 1;
    }
    if (g_5394 == g_5398 + 26) {
        trigger = 1;
    }
    if (g_5394 == g_5398 + 34) {
        trigger = 1;
    }
    if (trigger) {
        fn_1318(0, 1, &pos);
        for (i = 0; i < 4; i++) {
            AnimatedParticleSlot *s = fn_4b40();
            if (s == 0) {
                break;
            }
            fn_4438(&s->animation, func_002B49A0(g_b410, 9, 0));
            MMI_COPY_VEC_A3(&s->pos, &pos);
            s->pos[0] += func_002B3DB0(1.0f);
            s->pos[2] += func_002B3DB0(1.0f);
            s->velocity[0] = func_002B3DB0(0.25f) + func_002B3DB0(0.25f);
            s->velocity[1] = func_002B3DB0(0.3f) + (-0.35f);
            s->velocity[2] = func_002B3DB0(0.25f) + func_002B3DB0(0.25f);
            s->angle = func_002B3DB0(3.1415927f);
            s->acceleration[0] = s->velocity[0] * (-1.0f / 28.0f);
            s->acceleration[1] = s->velocity[1] * (-1.0f / 28.0f);
            s->acceleration[2] = s->velocity[2] * (-1.0f / 28.0f);
            s->scaleDuration = 8;
            s->baseScale = 0.015000001f;
            s->scaleFactor = 10.0f;
            s->life = -1;
            s->accelerationScale = 1.0f;
            s->scaleFrame = 0;
            s->colorDuration = 0;
            s->delay = 0;
        }
    }
}
