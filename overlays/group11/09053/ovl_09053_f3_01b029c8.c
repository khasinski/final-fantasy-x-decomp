#include "p7_overlay.h"

/* F3 TU rank 38. */

void func_01B029C8(int idx, float f, int a1)
{
    int chr;

    if (D_01B005A0.mode == 0) {
        chr = effect_target_get_chr_id(idx);
        if (chr < 32) {
            MsSetChrTransparent(chr, f, a1);
            return;
        }
    }
    Ch_SetTransparent(effect_target_get_handle(idx), f, a1);
}

void func_01B02A58(int idx, void *m)
{
    void *h = effect_target_get_handle(idx);
    int mode = D_01B005A0.mode;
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

void func_01B02AF8(int idx, int a1, int a2)
{
    int chr = effect_target_get_chr_id(idx);

    MsSetChrDirTarget(D_01B005A0.chr, 2, 0, chr, a1, a2);
}
