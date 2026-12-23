#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern void *g_pppPacketPtr;
extern s32 D_01B00848;
extern void *D_01B00850;
extern int D_01B0085C;
extern struct PtrHolder8 *D_01B00864;
extern u8 D_01B00878[];
extern s32 D_01B00AB0;
extern s32 D_01B00AB4;
extern s32 D_01B00C48[];
extern s32 D_01B00D58[];

extern s32 timed_effect_ring_update(void *);
extern void timed_effect_ring_end_quiet(void *);
s32 death_main_update(void) {
    s32 ret;

    if (D_01B00848 == 0) {
        return 0;
    }
    g_pppUpdatePaused = 0;
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    }
    {
        void *h = D_01B00878;
        *(void **)&g_PppCurrentHeapMgr = h;
    }
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B00850;
    if (D_01B00AB4 != 0) {
        ret = timed_effect_ring_update(D_01B00C48);
    } else {
        ret = timed_effect_ring_update(D_01B00D58);
    }
    if (ret == 0) {
        if (D_01B00AB4 != 0) {
            timed_effect_ring_end_quiet(D_01B00C48);
        } else {
            timed_effect_ring_end_quiet(D_01B00D58);
        }
        MsEffectTerminate(D_01B0085C);
        return 1;
    }
    if (D_01B00AB4 != 0) {
        if (D_01B00C48[0] == 5) {
            op_oef2_se_3d_on(D_01B00864, D_01B00AC0, 0x100);
        }
    } else {
        if (D_01B00D58[0] == 5) {
            op_oef2_se_3d_on(D_01B00864, D_01B00AC0, 0x100);
        }
    }
    D_01B00AB0++;
    return 1;
}
