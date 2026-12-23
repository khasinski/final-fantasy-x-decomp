#include "common.h"

#include "ovl_resident.h"
extern int D_01B00534;
extern int D_01B00538;
extern int D_01B0053C;
extern void *D_01B00544;
extern void *D_01B00548;
extern void *D_01B0054C;
extern int D_01B00554;
extern u8 D_01B00560;
extern int D_01B00850;
extern u8 D_01B00878;
extern char D_01B02BA8[];

extern void *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;

extern int func_01B01E48(char *, ...);
extern void timed_effect_ring_update(void *);
extern int timed_effect_ring_end(void *);
#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B00534
#define SHARED_S2 D_01B00538
#define SHARED_S3 D_01B00554
#define SHARED_S4 D_01B0053C
#include "shared/func_01B01A08_09089.inc.c"
#include "ovl_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int shield_break_effect_update(void)
{
    if (D_01B0053C == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &D_01B00560;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    g_pppPacketPtr = D_01B00544;
    D_01B0054C = D_01B00548;
    if (AtelGetEffectFlag(0) != 0) {
        timed_effect_ring_update(&D_01B00878);
    }
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_end(&D_01B00878);
        func_01B01E48(D_01B02BA8, D_01B00850);
        MsEffectTerminate(D_01B00554);
        return 1;
    }
    D_01B00850++;
    return 1;
}
