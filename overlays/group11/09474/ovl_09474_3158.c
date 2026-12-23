#include "common.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 *D_01B0A480;

extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void effect_target_set_hide_effect(s32, s32);

void yojimbo_summon_gate_show(void) {
    u8 *s = D_01B0A480;
    u8 *pb90 = s + 0xB90;

    effect_target_set_org_mtx(2, pb90);
    copy_vec(s + 0xCB0, s + 0xC70);
    copy_vec(s + 0xCC0, s + 0xC80);
    effect_target_make_scale_rot_mtx(2, pb90, s + 0xCB0);
    effect_target_set_hide_effect(2, 0);
}
