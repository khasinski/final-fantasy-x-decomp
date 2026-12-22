#include "color_track.h"
#include "common.h"
#include "vu0.h"

static inline void copy_vec_from_sp(void *dst, void *src) {
    __asm__ volatile("lq $7, %0" : : "m"(*(u_long128 *)src), "r"(dst) : "$7", "memory");
    MMI_COPY_SQ_A3(dst);
}

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    float fD0[4];
} Sub390;

typedef struct {
    u8 pad00[0x130];
    u8 f130[0x260];
    Sub390 f390;
    u8 pad470[0x1790];
    float f1C00[4];
    u8 pad1C10[0x20];
    float f1C30[4];
    float f1C40[4];
    u8 pad1C50[0x10];
    ColorTrack f1C60;
    u8 pad1D00[0x210];
    float f1F10;
    u8 pad1F14[0xC];
    int w1F20;
} ObjA310_09494_2fd8;

extern u8 effect_apply_damage_all[];
extern u8 D_01B0A228[];
extern ObjA310_09494_2fd8 *D_01B0A310;

extern void func_01B02D40(void);
extern void particle_mgr_free(void *, void *);
extern void particle_mgr_start(void *, void *, float, int, int, int, void *);
extern void effect_color_flash_start(ColorTrack *, int);
extern void effect_target_set_visible(int, int);

void func_01B02FD8(void)
{
    float tmp[4];
    ObjA310_09494_2fd8 *s2 = D_01B0A310;
    float f1;
    float f2;
    float *s3;
    int i;

    if (s2->w1F20 > 0) {
        func_01B02D40();
        s2->w1F20--;
        f1 = (float)s2->w1F20 / 12.0f;
    } else {
        f1 = 1.0f;
    }
    f2 = 1.0f - f1;
    s3 = s2->f1C40;
    {
        float *dst = s2->f1C00;
        float *p0 = s3;
        for (i = 0; i < 3; i++) {
            tmp[i] = p0[i] * f2 + s2->f1C30[i] * f1;
        }
        tmp[3] = 1.0f;
        copy_vec_from_sp(dst, tmp);
    }

    if (s2->w1F20 == 0) {
        Sub390 *f390 = &s2->f390;
        u8 *a228 = D_01B0A228;
        particle_mgr_free(a228, s2->f130);
        particle_mgr_start(a228, f390, 0.02f, 3, 0, 0, effect_apply_damage_all);
        {
            /* DEBT(REG): Use v1 for the quadword destination. */
            register float *f460 __asm__("$3") = s2->f390.fD0;
            __asm__ volatile("lq $7, 0(%0)" : : "r"(s3), "r"(f460) : "$7", "memory");
            MMI_COPY_SQ_A3(f460);
        }
        f390->fC4 = s2->f1F10;
        {
            ColorTrack *p = &s2->f1C60;
            p->start[3] = 0x80;
            p->start[2] = 0xFF;
            p->start[1] = 0xFF;
            p->start[0] = 0xFF;
            p->end[0] = 0xFF;
            p->end[1] = 0xFF;
            p->end[2] = 0xFF;
            p->end[3] = 0;
            p->delay = 0;
            p->blend = 0x48;
            p->fix = 0;
            effect_color_flash_start(p, 0x14);
        }
        effect_target_set_visible(1, 0);
        s2->w1F20--;
    }
}
