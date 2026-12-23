#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern int D_01B00540;
extern int D_01B00544;
extern int D_01B007EC;
extern int D_01B007F4;
extern int D_01B007F8;
extern u8 D_01B00808;
extern int D_01B012C0;
extern u8 D_01B012D0;
extern u8 D_01B013E0;
extern u8 D_01B014F0;
extern char D_01B04DE0[];

extern void *g_PppCurrentHeapMgr;
extern int g_pppPacketPtr;

extern int func_01B03970(char *, ...);
extern int timed_effect_ring_update(void *);
extern int timed_effect_ring_end(void *);

int macalania_spring3_effect_update(void)
{
    if (D_01B007EC == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &D_01B00808;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    g_pppPacketPtr = D_01B007F4;
    if (AtelGetEffectFlag(0) != 0) {
        timed_effect_ring_update(&D_01B012D0);
    }
    if (AtelGetEffectFlag(1) != 0) {
        if (D_01B00540 == 0) {
            D_01B00540 = 1;
            timed_effect_ring_end(&D_01B012D0);
        }
        timed_effect_ring_update(&D_01B013E0);
    }
    if (AtelGetEffectFlag(2) != 0) {
        if (D_01B00544 == 0) {
            D_01B00544 = 1;
            timed_effect_ring_end(&D_01B013E0);
        }
        timed_effect_ring_update(&D_01B014F0);
    }
    if (AtelGetEffectFlag(3) != 0) {
        timed_effect_ring_end(&D_01B014F0);
        func_01B03970(D_01B04DE0, D_01B012C0);
        MsEffectTerminate(D_01B007F8);
        return 1;
    } else {
        D_01B012C0++;
    }
    return 1;
}
