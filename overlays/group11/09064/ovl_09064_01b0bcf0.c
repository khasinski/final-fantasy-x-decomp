#include "common.h"
#include "ffx/op_timed.h"

#include "ovl_resident.h"
#include "externs.h"
extern void *D_01B00338[2];
extern void *D_01B00460;
extern s32 D_01B00468;
extern void *D_01B00470[];
extern void *D_01B004F0;
extern s32 D_01B0A770;
extern s32 D_01B0A7B8;
extern u8 D_01B0A7C0[];
extern u8 D_01B0A8D0[];
extern u8 D_01B0A9E0[];
extern float g_pppCameraMatrix[4][4];
extern float g_pppScreenMatrix[4][4];

extern s32 func_01B0CBB8(void *);
extern void func_01B0ACA0(s32);
extern void func_001CDDD8(s32);
extern int op_oef2_se_on(void *, s32, s32);

s32 ovl_09064_01b0bcf0(void)
{
    if (D_01B00404 == 0) {
        return 0;
    }

    g_PppCurrentHeapMgr = D_01B004F8;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B00454;

    if (D_01B00340 == 0) {
        MsSetDamage(D_01B0045C, -5, 0);
        func_001CDDD8(D_01B0045C);
        return 1;
    }

    if (D_01B0A7B8 != 0) {
        s32 i;
        func_01B0CBB8(D_01B0A7C0);
        func_01B0CBB8(D_01B0A8D0);
        func_01B0CBB8(D_01B0A9E0);
        func_01B0CBB8(D_01B0AAF0);
        op_func_before_wot_free((u32)D_01B00460);
        op_wot_triger(0);

        for (i = 0; i < D_01B00468; i++) {
            Ch_DrawSetSituation(D_01B00470[i], 0);
        }

        for (i = 0; i < 2; i++) {
            if (D_01B00338[i] != 0) {
                Ch_DrawSetSituation(D_01B00338[i], 0);
            }
        }

        func_01B0ACA0(1);
        func_001CDDD8(D_01B0045C);
        return 1;
    }

    if (D_01B0A770 == 0) {
        op_oef2_se_on(D_01B004F0, 64, 256);
    }
    D_01B0A770++;
    return 1;
}
