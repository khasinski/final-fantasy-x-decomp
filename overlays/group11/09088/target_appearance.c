#include "shared/target/target_list_scene.h"

#include "shared/battle/resident_api.h"
#include "target_mode.h"
extern int MsSetChrTransparent(int, float, int);
/* DEBT(TYPE): This overlay tail call supplies five arguments. The
 * resident MsSetChrDirTarget also reads t1, left untouched here. */
extern int MsSetChrDirTarget(int, int, int, int, int);


void effect_target_set_transparent(int idx, int frames, float alpha)
{
    MsSetChrTransparent(effect_target_get_chr_id(idx), alpha, frames);
}

void effect_target_set_org_mtx(int idx, void *mtx)
{
    float buf[4];
    struct Chr *chr = effect_target_get_handle(idx);

    if (mtx != 0) {
        Ch_GetRootGlobalMatrix(chr, mtx);
    } else if (g_targets_mode == 0) {
        int chr_id = effect_target_get_chr_id(idx);
        MsGetChrPos(chr_id, buf);
        MsSetChrPos(chr_id, buf);
    }
    Ch_SetOrgMatrix(chr, mtx);
}

void effect_target_face_target(int idx, int rampFrames, int holdFrames)
{
    int chr_id = effect_target_get_chr_id(idx);
    MsSetChrDirTarget(g_targets.caster, 2, chr_id, rampFrames, holdFrames);
}
