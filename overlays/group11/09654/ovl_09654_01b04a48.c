#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
extern u8 g_sym_0aa8[];

extern void *effect_chr_alloc_with_mgrp(int);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern void effect_target_set_hide_effect(int, int);

void zanmato_short_alloc_blade_prop(void)
{
    u8 *st = g_state_db20;
    u8 *sym = g_sym_0aa8;
    u8 *p = st + 0xC20;
    void *h;
    u8 *dst;
    u8 *src;

    h = effect_chr_alloc_with_mgrp(0x3018);
    sym[0x14] = 0x20;
    *(void **)(sym + 0xC4) = h;
    Ch_EnClip(h, 0);
    effect_target_set_org_mtx(0, p);
    dst = st + 0xC80;
    src = st + 0xC60;
    MMI_COPY_VEC_A3(dst, src);
    {
        u8 *src2 = st + 0xC70;
        st = st + 0xC90;
        MMI_COPY_VEC_A3(st, src2);
    }
    effect_target_make_scale_rot_mtx(0, p, dst);
    effect_target_set_hide_effect(0, 1);
}

void zanmato_short_fade_in(void)
{
    u8 *st = g_state_db20;

    Sg_SetFocus(0, 0x8000);
    Sg_SetFocus(1, 0x10000);
    effect_screen_fade_gray_start(st + 0x17B0, 0x14, 0, 1.0f, 0.5f);
}
