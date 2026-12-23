/* EE Battle-Effect Overlay: group 0x11, file 09541
 * .text: 0x01B00BA0..0x01B00C68 (1 function).
 */
#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern void *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;
extern void *D_01B003CC;
extern int D_01B003D0;
extern u8 D_01B003E0[];
extern char D_01B02338[];

extern int func_01B010B8(const char *, int);
extern int timed_effect_ring_update(void *);
extern int timed_effect_ring_end(void *);
int bevelle_transform_update(void)
{
    if (D_01B003C4 == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = D_01B003E0;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B003CC;
    if (AtelGetEffectFlag(0) != 0) {
        timed_effect_ring_update(D_01B004B0);
    }
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_end(D_01B004B0);
        func_01B010B8(D_01B02338, D_01B00490);
        MsEffectTerminate(D_01B003D0);
        return 1;
    }
    D_01B00490++;
    return 1;
}
