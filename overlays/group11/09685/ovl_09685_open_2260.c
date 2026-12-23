/* EE Battle-Effect Overlay: group 0x11, file 09685
 * .text: 0x01B02260..0x01B02458 (2 functions).
 */
#include "common.h"
#include "ffx/op_timed.h"

#include "ovl_resident.h"
extern void *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;
extern int D_01B0044C;
extern int D_01B00450;
extern int D_01B00454;
extern void *D_01B0045C;
extern void *D_01B00460;
extern void *D_01B00464;
extern int D_01B0046C;
extern u8 D_01B00478[];
extern int D_01B00E70;
extern s32 D_01B00E74;
extern u8 D_01B00F98[];
extern u8 D_01B010A8[];
extern char D_01B04508[];
extern char D_01B04530[];

extern int func_01B02910(const char *, ...);
extern int timed_effect_ring_update(void *);
extern int timed_effect_ring_end(void *);
#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B0044C
#define SHARED_S2 D_01B00450
#define SHARED_S3 D_01B0046C
#define SHARED_S4 D_01B00454
#include "shared/func_01B01A08_09089.inc.c"
#include "ovl_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int jecht_shot_effect_update(void)
{
    if (D_01B00454 == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = D_01B00478;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B0045C;
    D_01B00464 = D_01B00460;
    if (AtelGetEffectFlag(0xD) != 0) {
        timed_effect_ring_end(D_01B00F98);
        op_func_before_wot_free((u32)D_01B00E74);
        op_wot_triger(0);
        func_01B02910(D_01B04508);
        func_01B02910(D_01B04530, D_01B00E70);
        MsEffectTerminate(D_01B0046C);
        return 1;
    }
    if (AtelGetEffectFlag(0xB) != 0) {
        timed_effect_ring_update(D_01B010A8);
    }
    if (AtelGetEffectFlag(0xC) != 0) {
        timed_effect_ring_end(D_01B00F98);
        timed_effect_ring_end(D_01B010A8);
        op_func_before_wot_free((u32)D_01B00E74);
        op_wot_triger(0);
        func_01B02910(D_01B04530, D_01B00E70);
        MsEffectTerminate(D_01B0046C);
        return 1;
    }
    D_01B00E70++;
    return 1;
}
