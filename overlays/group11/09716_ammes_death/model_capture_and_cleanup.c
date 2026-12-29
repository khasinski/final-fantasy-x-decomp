#include "ffx/model_work.h"
#include "common.h"

#include "shared/battle/resident_api.h"
extern void *g_caster_mdc;

extern void *effect_target_get_handle(int);
struct Chr;
extern u16 Ch_TextureGetNbClut(struct Chr *chr);
extern u8 *Ch_ClutGetPtr(void *, int);
extern void *Ch_TextureGetClutPtr(struct Chr *chr, int i, s32 *out);
extern int effect_target_set_calc_norm(int, int);

void boss_hsv_death_cleanup(void)
{
    int size;
    int i;
    void *boss = effect_target_get_handle(-1);
    int count = Ch_TextureGetNbClut(boss);

    for (i = 0; i < count; i++) {
        u8 *src = Ch_ClutGetPtr(boss, i);
        u8 *dst = Ch_TextureGetClutPtr(boss, i, &size);
        int offset;

        for (offset = 0; offset < size; offset += 16) {
            *(u_long128 *)(dst + offset) = *(u_long128 *)(src + offset);
        }
    }

    Ch_ClutDispose(boss);
    effect_target_set_calc_norm(-1, 0);
}

void boss_hsv_death_build_mdc(void)
{
    void *boss = effect_target_get_handle(-1);

    Ch_TextureSetImageBase(boss, -1, 0x3C00);
    Ch_TextureSetClutBase(boss, -1, 0x2EE0);
    op_mdc_all_make_delhide(g_caster_mdc, boss, 1, 0);
    Ch_TextureSetImageBase(boss, -1, -1);
    Ch_TextureSetClutBase(boss, -1, -1);
    effect_target_set_calc_norm(-1, 1);
}
