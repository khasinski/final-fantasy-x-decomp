#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern void *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;
extern s32 D_01B0099C;
extern void *D_01B009A4;
extern void *D_01B009B0;
extern void *D_01B009B4;
extern void *D_01B009BC;
extern u8 D_01B009D8[];
extern s32 D_01B00F50;
extern u8 D_01B011F8[];

extern s32 func_01B04688(void *);
extern void func_001CDDD8(void *);

s32 func_01B03660(void) {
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
    if (func_01B04688(D_01B011F8) == 0) {
        func_001CDDD8(D_01B009BC);
        return 1;
    }
    D_01B00F50++;
    return 1;
}
