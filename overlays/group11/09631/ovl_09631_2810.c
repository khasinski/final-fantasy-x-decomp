#include "common.h"
#include "vu0.h"
#include "externs.h"



void particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);

void bahamut_summon_start_emblem_burst(void)
{
    u8 *s0 = g_scene_work;
    u8 *s1 = s0 + 0x4C0;

    particle_mgr_start(g_particle_mgr, s1, 4, 0, 0, 0, 0.8f);
    {
        u8 *dst = s0 + 0x590;
        MMI_COPY_VEC_A3(dst, s0 + 0xA60);
    }
    *(float *)(s1 + 0xC4) = *(float *)(s0 + 0x3148);
}
