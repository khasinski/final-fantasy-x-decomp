#include "common.h"
#include "ffx/op_timed.h"
#include "ovl_resident.h"
extern int D_01B00400, D_01B003D8, D_01B00648, D_01B00424, D_01B00420, D_01B004E0, D_01B00530;
extern void *D_01B00408, *g_PppCurrentHeapMgr, *g_pppPacketPtr;
extern void title_vram_swap_draw_cb(void *arg0, void *arg1);
extern u8 D_01B00430[], g_pppScreenMatrix[], g_pppCameraMatrix[], D_01B00538[];
extern int TkGetControlerHist(int, int, int);
extern int timed_effect_ring_end_quiet(void *);

int title_update(void) {
    if (D_01B00400 == 0) {
        return 0;
    }
    { int *p530 = &D_01B00530; *p530 = TkGetControlerHist(0, 0, 0); }
    g_PppCurrentHeapMgr = D_01B00430;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B00408;
    if (AtelGetEffectFlag(0) && D_01B003D8 == 0) {
        D_01B00648 = 0;
        D_01B00424 = op_func_before_wot_set(title_vram_swap_draw_cb, 0, 0, 0);
        op_wot_triger(1);
        D_01B003D8++;
    }
    if (AtelGetEffectFlag(1)) {
        op_func_before_wot_free(D_01B00424);
        op_wot_triger(0);
        timed_effect_ring_end_quiet(D_01B00538);
        MsEffectTerminate(D_01B00420);
        return 1;
    }
    D_01B004E0++;
    return 1;
}
