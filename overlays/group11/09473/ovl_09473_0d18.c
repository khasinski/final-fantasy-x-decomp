#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern void *D_01B00698;
extern int D_01B0069C;
extern int D_01B00768;
extern unsigned char D_01B00770[];
extern void *g_pppPacketPtr;
extern void func_01B013B0(int, int);
extern int timed_effect_ring_update(void *);
extern int timed_effect_ring_end_quiet(void *);
int instant_death_update(void) {
    if (D_01B00690 == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = D_01B006B0;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B00698;
    func_01B013B0(32, 26);
    if (timed_effect_ring_update(D_01B00770) == 0) {
        timed_effect_ring_end_quiet(D_01B00770);
        MsEffectTerminate(D_01B0069C);
        return 1;
    }
    D_01B00768++;
    return 1;
}
