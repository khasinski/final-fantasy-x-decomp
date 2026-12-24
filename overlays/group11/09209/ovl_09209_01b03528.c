#include "vu0.h"
#include "common.h"
#include "externs.h"

extern s32 particle_mgr_start(void *, void *, s32, float, s32, s32, s32);
extern void effect_color_flash_start(void *, s32);
extern void effect_zoom_blur_start(void *, s32);

static inline void copy_vec128(void *dst, void *src)
{
    u_long128 *d = (u_long128 *)dst;
    u_long128 *s = (u_long128 *)src;
    MMI_COPY_VEC_A3(d, s);
}

void diamond_dust_freeze_burst_start(void)
{
    u8 *s0 = g_scene_work;
    u8 *s1 = g_particle_mgr;
    u8 *s2 = s0 + 0x9E0;
    u8 *s3;

    particle_mgr_free(s1, s0 + 0x260);
    s3 = s0 + 0x390;
    particle_mgr_start(s1, s3, 3, 0.13f, 0, 0, 0);
    copy_vec128(s0 + 0x460, s2);
    *(float *)(s3 + 0xC4) = *(float *)(s0 + 0x6278);
    *(float *)(s3 + 0xD4) -= 15.0f;
    *(float *)(s3 + 0xE8) = -5.0f;

    s3 = s0 + 0x5F0;
    particle_mgr_start(s1, s3, 5, 0.08f, 0, 0, 0);
    copy_vec128(s0 + 0x6C0, s2);
    {
        s32 idx = *(s32 *)(s0 + 0x62AC);
        u8 *cur = s0 + idx * 0x130;
        *(u16 *)(cur + 0x124) &= ~1;
    }
    *(float *)(s3 + 0xC4) = *(float *)(s0 + 0x6278);
    *(float *)(s3 + 0xD4) -= 15.0f;
    *(float *)(s3 + 0xE8) = -5.0f;

    {
        u8 *p = s0 + 0x5B40;
        p[0x82] = 0xFF;
        p[0x81] = 0xFF;
        p[0x80] = 0xFF;
        p[0x83] = 0x80;
        p[0x84] = 0xFF;
        p[0x85] = 0xFF;
        p[0x86] = 0xFF;
        p[0x87] = 0;
        *(s32 *)(p + 0x88) = 0;
        p[0x98] = 0x48;
        p[0x99] = 0;
        effect_color_flash_start(p, 0x18);
    }
    {
        u8 *p = s0 + 0x5DC0;
        p[0xF0] = 0x80;
        p[0xF1] = 0x80;
        p[0xF2] = 0x80;
        p[0xF3] = 0x30;
        *(u16 *)(p + 0x124) = 4;
        *(float *)(p + 0xFC) = 0.05f;
        *(s32 *)(p + 0x120) = 0;
        *(s32 *)(p + 0x110) = 0;
        *(s32 *)(p + 0xF8) = 0;
        *(s32 *)(p + 0x100) = 0;
        effect_zoom_blur_start(p, 0x32);
    }
}
