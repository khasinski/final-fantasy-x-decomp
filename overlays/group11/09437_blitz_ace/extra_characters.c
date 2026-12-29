#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/blitz_ace_scene.h"

extern void effect_chr_load_start(int);

void blitz_ace_cleanup(void)
{
    BlitzAceWork *w = g_scene_work;
    Sg_SetPause(0);
    Ch_Dispose(effect_target_get_handle(1));
    if (w->partnerModel != -1) {
        Ch_Dispose(effect_target_get_handle(2));
    }
    effect_target_set_org_mtx(-1, 0);
}

void blitz_ace_load_extra_chrs(void)
{
    BlitzAceWork *w = g_scene_work;
    effect_chr_load_start(0x4029);
    if (w->partnerModel != -1) {
        effect_chr_load_start(w->partnerModel);
    }
}
