#include "vu0.h"
#include "common.h"

extern u8 g_particle_mgr[];
extern u8 *g_scene;

int particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void vec3_add_rotated_offset(void *a0, void *a1, void *a2);
void yojimbo_summon_get_staff_tip_pos(void *a0);

void yojimbo_summon_staff_burst_start(void)
{
    float v0[4];
    float v1[4];
    u8 *s0 = g_scene;
    u8 *s2 = s0 + 0x720;
    u8 *s1;

    particle_mgr_start(g_particle_mgr, s2, 6, 0, 0, 0, 0.0075f);
    s1 = s0 + 0x7F0;
    {
        u8 *src = s0 + 0xCD0;
        MMI_COPY_VEC_A3(s1, src);
    }
    *(float *)(s2 + 0xC4) = *(float *)(s0 + 0xEC8);
    v0[0] = 0.0f;
    v0[1] = *(float *)(s0 + 0xEC8);
    v0[2] = 0.0f;
    v0[3] = 1.0f;
    v1[0] = -6.0f;
    v1[1] = -24.0f;
    v1[2] = 0.0f;
    v1[3] = 1.0f;
    vec3_add_rotated_offset(v0, s1, v1);
    yojimbo_summon_get_staff_tip_pos(s1);
}
