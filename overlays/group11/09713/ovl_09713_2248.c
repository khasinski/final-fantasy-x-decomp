#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern int D_53C;
extern void *D_544;
extern void *D_548;
extern void *D_54C;
extern int D_554;
extern u8 D_560;
extern int D_850;
extern u8 D_878;

extern void *g_pppPacketPtr;

extern int func_DBG(char *, ...);
extern void timed_effect_ring_update(void *);
extern int timed_effect_ring_end(void *);
int yu_yevon_effect_update(void)
{
    if (D_53C == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &D_560;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    g_pppPacketPtr = D_544;
    D_54C = D_548;
    if (AtelGetEffectFlag(0) != 0) {
        timed_effect_ring_update(&D_878);
    }
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_end(&D_878);
        func_DBG(D_STR, D_850);
        MsEffectTerminate(D_554);
        return 1;
    }
    D_850++;
    return 1;
}
