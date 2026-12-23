#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern int D_01B0065C;
extern u8 D_01B00678;
extern u8 D_01B00C40;
extern char D_01B028F8[];

extern void *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;

extern int func_01B02430(char *, ...);
extern void timed_effect_ring_update(void *);
extern int timed_effect_ring_end(void *);
int macalania_spring1_effect_update(void)
{
    if (D_01B0065C == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &D_01B00678;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    g_pppPacketPtr = D_01B00664;
    if (AtelGetEffectFlag(0) != 0) {
        timed_effect_ring_update(&D_01B00C40);
    }
    if (AtelGetEffectFlag(2) != 0) {
        timed_effect_ring_update(&D_01B00D50);
    }
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_end(&D_01B00C40);
        timed_effect_ring_end(&D_01B00D50);
        func_01B02430(D_01B028F8, D_01B00C30);
        MsEffectTerminate(D_01B00668);
        return 1;
    }
    D_01B00C30++;
    return 1;
}
