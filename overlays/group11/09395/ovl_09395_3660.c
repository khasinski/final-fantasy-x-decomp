#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern void *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;
extern s32 D_01B0099C;
extern void *D_01B009A4;
extern void *D_01B009B0;
extern void *D_01B009B4;
extern int D_01B009BC;
extern u8 D_01B009D8[];
extern s32 D_01B00F50;
extern u8 D_01B011F8[];

extern s32 timed_effect_ring_update(void *);
s32 mega_death_main_update(void) {
    if (D_01B0099C == 0) {
        return 0;
    }
    g_pppUpdatePaused = 0;
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    }
    g_PppCurrentHeapMgr = D_01B009D8;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B009A4;
    D_01B009B4 = D_01B009B0;
    if (timed_effect_ring_update(D_01B011F8) == 0) {
        MsEffectTerminate(D_01B009BC);
        return 1;
    }
    D_01B00F50++;
    return 1;
}
