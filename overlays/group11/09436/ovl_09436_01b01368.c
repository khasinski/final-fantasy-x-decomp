#include "vu0.h"
#include "vu0_overlay.h"

typedef struct {
    char pad00[0xF80];
    float vF80[4];
    float vF90[4];
    char padFA0[0x30];
    float vFD0[4];
    char padFE0[0x44C4];
    s32 i54A4;
    char pad54A8[8];
    s32 i54B0;
} Work1368;

extern Work1368 *g_scene_work;
extern void effect_target_get_opt_pos(s32, s32, float *);
extern float vec3_distance(float *, float *);

void energy_rain_plan_vault(void)
{
    Work1368 *s0 = g_scene_work;
    float *s2 = s0->vF80;
    float *s1 = s0->vF90;
    float *a1;
    s32 n;
    float inv;

    effect_target_get_opt_pos(s0->i54A4, 1, s1);
    s0->vF90[1] += 5.0f;
    n = (s32)(vec3_distance(s2, s1) * 0.5f);
    if (n <= 8) {
        n = 9;
    }
    if (n >= 16) {
        n = 15;
    }
    a1 = s0->vFD0;
    OVL_SUB_XYZ_SRC_FIRST(a1, s1, s2);

    inv = 1.0f / (float)n;
    OVL_SCALE_XYZ_V1(a1, a1, inv);

    s0->i54B0 = n;
    s0->vFD0[3] = 0.0f;
}
