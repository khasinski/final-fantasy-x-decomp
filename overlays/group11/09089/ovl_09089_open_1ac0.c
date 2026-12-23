/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B01AC0..0x01B01BE8 (1 function).
 */
#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern void *g_pppPacketPtr;
extern void *D_01B005E8;
extern char D_01B02C30[];

extern int func_01B020A0(const char *, int);
extern int timed_effect_ring_update(void *);
extern int timed_effect_ring_end(void *);
int spring_effect_draw(void)
{
    if (D_01B005E0 == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = D_01B005F8;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B005E8;
    if (AtelGetEffectFlag(0) != 0) {
        timed_effect_ring_update(D_01B00A18);
        timed_effect_ring_update(D_01B00C38);
    }
    if (AtelGetEffectFlag(4) != 0) {
        timed_effect_ring_update(D_01B00908);
    }
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_end(D_01B00A18);
    }
    if (AtelGetEffectFlag(2) != 0) {
        timed_effect_ring_update(D_01B00B28);
    }
    if (AtelGetEffectFlag(3) != 0) {
        timed_effect_ring_end(D_01B00B28);
        timed_effect_ring_end(D_01B00C38);
        func_01B020A0(D_01B02C30, D_01B008B0);
        MsEffectTerminate(D_01B005EC);
        return 1;
    }
    D_01B008B0++;
    return 1;
}

int func_01B01BE8(void)
{
    return 1;
}

int func_01B01BF0(void)
{
    return 1;
}
