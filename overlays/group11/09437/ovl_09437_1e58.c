#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x1F1C];
    int w1F1C;
} Work1E58;

extern Work1E58 *g_scene_work;
extern void *effect_target_get_handle(int);
extern void effect_target_set_org_mtx(int, int);
extern void effect_chr_load_start(int);

void blitz_ace_cleanup(void)
{
    Work1E58 *w = g_scene_work;
    Sg_SetPause(0);
    Ch_Dispose(effect_target_get_handle(1));
    if (w->w1F1C != -1) {
        Ch_Dispose(effect_target_get_handle(2));
    }
    effect_target_set_org_mtx(-1, 0);
}

void blitz_ace_load_extra_chrs(void)
{
    Work1E58 *w = g_scene_work;
    effect_chr_load_start(0x4029);
    if (w->w1F1C != -1) {
        effect_chr_load_start(w->w1F1C);
    }
}
