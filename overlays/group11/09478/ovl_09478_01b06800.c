#include "vu0.h"
#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern u8 D_01B00EE8[];

extern void *effect_chr_alloc_with_mgrp(int);
extern void effect_target_set_org_mtx(int, void *);
extern void zanmato_capture_blade_mdc(void);
extern void effect_target_set_hide_effect(int, int);

void zanmato_alloc_blade_prop(void)
{
    u8 *s0 = D_01B102F0;
    u8 *s1 = D_01B00EE8;
    u8 *s2 = s0 + 0xC20;
    void *r;

    r = effect_chr_alloc_with_mgrp(0x3018);
    s1[0x14] = 0x20;
    *(void **)(s1 + 0xC4) = r;
    Ch_EnClip(r, 0);
    effect_target_set_org_mtx(0, s2);
    MMI_COPY_VEC_A3(s0 + 0xC80, s0 + 0xC60);
    MMI_COPY_VEC_A3(s0 + 0xC90, s0 + 0xC70);
    effect_target_make_scale_rot_mtx(0, s2, s0 + 0xC80);
    zanmato_capture_blade_mdc();
    effect_target_set_hide_effect(0, 1);
}
