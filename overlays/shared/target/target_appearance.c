#include "effect_targets.h"

/* F3 TU rank 38. */

void effect_target_set_transparent(int idx, float opacity, int frames)
{
    int chr;

    if (g_targets.mode == 0) {
        chr = effect_target_get_chr_id(idx);
        if (chr < 32) {
            MsSetChrTransparent(chr, opacity, frames);
            return;
        }
    }
    Ch_SetTransparent(effect_target_get_handle(idx), opacity, frames);
}

void effect_target_set_org_mtx(int idx, void *m)
{
    void *h = effect_target_get_handle(idx);
    int mode = g_targets.mode;
    float pos[4];
    int chr;

    if (m != 0) {
        Ch_GetRootGlobalMatrix(h, m);
    } else if (mode == 0) {
        chr = effect_target_get_chr_id(idx);
        if (chr < 32) {
            MsGetChrPos(chr, pos);
            MsSetChrPos(chr, pos);
        }
    }
    Ch_SetOrgMatrix(h, m);
}

void effect_caster_face_target(int idx, int rampFrames, int holdFrames)
{
    int chr = effect_target_get_chr_id(idx);

    MsSetChrDirTarget(g_targets.chr, 2, 0, chr, rampFrames, holdFrames);
}
