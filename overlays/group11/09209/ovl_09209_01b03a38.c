#include "common.h"
#include "externs.h"

extern void effect_zoom_blur_start(void *, int);

void diamond_dust_ice_layers_free_blur(void)
{
    u8 *s0 = g_scene_work;
    u8 *p;

    particle_mgr_free(g_particle_mgr, s0 + *(int *)(s0 + 0x62AC) * 0x130);
    particle_mgr_free(g_particle_mgr, s0 + 0x390);
    particle_mgr_free(g_particle_mgr, s0 + 0x4C0);
    p = s0 + 0x5DC0;
    *(u8 *)(p + 0xF0) = 0x80;
    *(u8 *)(p + 0xF1) = 0x80;
    *(u8 *)(p + 0xF2) = 0x80;
    *(u8 *)(p + 0xF3) = 0x30;
    *(u16 *)(p + 0x124) = 4;
    *(float *)(p + 0xF8) = 0.04f;
    *(float *)(p + 0xFC) = 0.02f;
    *(int *)(p + 0x120) = 0;
    *(int *)(p + 0x110) = 0;
    *(int *)(p + 0x100) = 0;
    effect_zoom_blur_start(p, 0x14);
}
