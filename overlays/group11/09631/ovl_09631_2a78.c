#include "vu0.h"
#include "p8_types.h"
#include "effect_script.h"
#include "common.h"

extern u8 *g_scene_work;
extern u8 g_particle_mgr[];

int particle_mgr_free(void *a0, void *a1);
void particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void effect_target_set_transparent(int a0, int a1, float f0);

#define SHARED_FN bahamut_summon_fade_ascent_emitters_step
#define SHARED_S1 g_scene_work
#define SHARED_S2 particle_mgr_free
#define SHARED_S3 g_particle_mgr
#include "shared/func_01B02C88_09212.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

void bahamut_summon_start_descent(void)
{
    u8 *s1 = g_scene_work;
    u8 *s0 = s1 + 0x130;
    float ang;

    particle_mgr_start(g_particle_mgr, s0, 1, 0, 0, 0, 0.25f);
    {
        u8 *dst = s1 + 0x200;
        u8 *src = s1 + 0xA60;
        MMI_COPY_VEC_A3(dst, src);
        *(float *)(s0 + 0xC4) = *(float *)(s1 + 0x3148);
        *(float *)(s0 + 0xD4) -= 200.0f;
        {
            u8 *dst2 = s1 + 0xA50;
            MMI_COPY_VEC_A3(dst2, dst);
        }
    }
    *(float *)(s1 + 0xA54) -= 260.0f;
    effect_target_set_transparent(-1, 1, 0.0f);
    ang = *(float *)(s1 + 0x3148) + 0.62831855f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *(float *)(s1 + 0xA44) = ang;
    *(float *)(s1 + 0xA84) = 0.15707964f;
    *(float *)(s1 + 0xA94) = 0.0031415927f;
    *(int *)(s1 + 0x3154) = 1;
}
