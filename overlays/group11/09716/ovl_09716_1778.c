#include "ffx/model_work.h"
#include "common.h"

#include "ovl_resident.h"
extern void *g_caster_mdc;

extern void *effect_target_get_handle(int);
struct Chr;
extern u16 Ch_TextureGetNbClut(struct Chr *chr);
extern u8 *Ch_ClutGetPtr(void *, int);
extern void *Ch_TextureGetClutPtr(struct Chr *chr, int i, s32 *out);
extern void effect_target_set_calc_norm(int, int);

void boss_hsv_death_cleanup(void)
{
    int sz;
    int s0;
    void *s2 = effect_target_get_handle(-1);
    int s3 = Ch_TextureGetNbClut(s2);

    for (s0 = 0; s0 < s3; s0++) {
        u8 *s1 = Ch_ClutGetPtr(s2, s0);
        u8 *t0 = Ch_TextureGetClutPtr(s2, s0, &sz);
        int a2;

        for (a2 = 0; a2 < sz; a2 += 16) {
            *(u_long128 *)(t0 + a2) = *(u_long128 *)(s1 + a2);
        }
    }

    Ch_ClutDispose(s2);
    effect_target_set_calc_norm(-1, 0);
}

void boss_hsv_death_build_mdc(void)
{
    void *s0 = effect_target_get_handle(-1);

    Ch_TextureSetImageBase(s0, -1, 0x3C00);
    Ch_TextureSetClutBase(s0, -1, 0x2EE0);
    op_mdc_all_make_delhide(g_caster_mdc, s0, 1, 0);
    Ch_TextureSetImageBase(s0, -1, -1);
    Ch_TextureSetClutBase(s0, -1, -1);
    effect_target_set_calc_norm(-1, 1);
}
