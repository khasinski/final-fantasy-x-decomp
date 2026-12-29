#include "shared/target/target_list_scene.h"

#include "shared/battle/resident_api.h"
#include "target_mode.h"
extern int MsSetChrTransparent(int, float, int);
/* DEBT(TYPE): This overlay tail call supplies five arguments. The
 * resident MsSetChrDirTarget also reads t1, left untouched here. */
extern int MsSetChrDirTarget(int, int, int, int, int);


void effect_target_set_transparent(int a0, int a1, float f)
{
    MsSetChrTransparent(effect_target_get_chr_id(a0), f, a1);
}

void effect_target_set_org_mtx(int a0, void *a1)
{
    float buf[4];
    struct Chr *s2 = effect_target_get_handle(a0);

    if (a1 != 0) {
        Ch_GetRootGlobalMatrix(s2, a1);
    } else if (g_targets_mode == 0) {
        int s0 = effect_target_get_chr_id(a0);
        MsGetChrPos(s0, buf);
        MsSetChrPos(s0, buf);
    }
    Ch_SetOrgMatrix(s2, a1);
}

void effect_target_face_target(int a0, int a1, int a2)
{
    int p = effect_target_get_chr_id(a0);
    MsSetChrDirTarget(g_targets.caster, 2, p, a1, a2);
}
