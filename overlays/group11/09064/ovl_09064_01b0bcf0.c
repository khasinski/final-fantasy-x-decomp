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
extern float D_006A3970[4][4];
extern float D_006A3A70[4][4];

extern s32 func_01B0CBB8(void *);
extern void func_01B0ACA0(s32);
extern void func_001CDDD8(s32);
extern int func_00294B70(void *, s32, s32);

s32 ovl_09064_01b0bcf0(void)
{
    if (D_01B00404 == 0) {
        return 0;
    }

    D_006A3924 = D_01B004F8;
    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    D_006A3BCC = D_01B00454;

    if (D_01B00340 == 0) {
        func_001C5E90(D_01B0045C, -5, 0);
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
        func_002B2C50(0);

        for (i = 0; i < D_01B00468; i++) {
            func_0010C790(D_01B00470[i], 0);
        }

        for (i = 0; i < 2; i++) {
            if (D_01B00338[i] != 0) {
                func_0010C790(D_01B00338[i], 0);
            }
        }

        func_01B0ACA0(1);
        func_001CDDD8(D_01B0045C);
        return 1;
    }

    if (D_01B0A770 == 0) {
        func_00294B70(D_01B004F0, 64, 256);
    }
    D_01B0A770++;
    return 1;
}
