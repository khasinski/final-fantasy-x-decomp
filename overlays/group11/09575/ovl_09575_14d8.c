#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
typedef unsigned char u8;

extern int D_01B00744;
extern void *D_01B0074C;
extern u8 D_01B00768[];
extern int D_01B008A0;

extern void *g_pppPacketPtr;

extern void func_01B01BB0(int, int);
extern int timed_effect_ring_update(void *);
extern void timed_effect_ring_end_quiet(void *);

int blaster_update(void)
{
    int r;

    if (D_01B00744 == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = D_01B00768;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B0074C;
    func_01B01BB0(0x20, 0x1A);
    if (D_01B008B4 == 0) {
        r = timed_effect_ring_update(D_01B008D0);
    } else {
        r = timed_effect_ring_update(D_01B009E0);
    }
    if (r == 0) {
        if (D_01B008B4 == 0) {
            timed_effect_ring_end_quiet(D_01B008D0);
        } else {
            timed_effect_ring_end_quiet(D_01B009E0);
        }
        MsEffectTerminate(D_01B00750);
        return 1;
    }
    D_01B008A0 += 1;
    return 1;
}
