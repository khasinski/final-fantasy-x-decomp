#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
typedef struct {
    s32 w00;
} RingObj;

extern s32 D_01B006A8;
extern void *D_01B006B0;
extern void *D_01B006B4;
extern void *D_01B006B8;
extern s32 D_01B006C0;
extern u8 D_01B006D0;
extern void *D_01B00DA4;
extern float D_01B00DC0[10][4];
extern s32 D_01B00E60;
extern RingObj D_01B00E68;
extern RingObj D_01B00F78;
extern RingObj D_01B01088;
extern RingObj D_01B01198;
extern RingObj D_01B012A8;
extern u8 D_01B03908[];
extern u8 D_01B03918[];
extern u8 D_01B03928[];
extern u8 D_01B03938[];
extern u8 D_01B03948[];
extern u8 D_01B03958[];

extern void *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;

struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
extern int func_01B02BC0(void *, ...);
extern int func_01B02C18(void *, ...);
extern void func_01B02C58(s32, s32);
extern void timed_effect_ring_update(void *);
extern void timed_effect_ring_end_quiet(void *);

int ss_liki_effect_update(void)
{
    s32 i;

    if (D_01B006A8 == 0) {
        return 0;
    }

    g_PppCurrentHeapMgr = &D_01B006D0;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    g_pppPacketPtr = D_01B006B0;
    D_01B006B8 = D_01B006B4;

    if (AtelGetEffectFlag(0) != 0) {
        func_01B02C58(0x20, 0x1A);
        func_01B02C18(D_01B03908, D_01B00E68.w00);
        timed_effect_ring_update(&D_01B00E68);
    }

    if (AtelGetEffectFlag(1) != 0) {
        func_01B02C58(0x20, 0x1B);
        func_01B02C18(D_01B03918, D_01B00F78.w00);
        if (D_01B00F78.w00 == 0) {
            for (i = 0; i < 10; i++) {
                Ch_ElemGetPos(D_01B00DA4, 0, 0, (struct Vec4 *)D_01B00DC0[i]);
            }
        }
        if (D_01B00F78.w00 < 0xAA) {
            s32 j;
            for (j = 8; j >= 0; j--) {
                D_01B00DC0[j + 1][0] = D_01B00DC0[j][0];
                D_01B00DC0[j + 1][1] = D_01B00DC0[j][1];
                D_01B00DC0[j + 1][2] = D_01B00DC0[j][2];
            }
            Ch_ElemGetPos(D_01B00DA4, 0, 0, (struct Vec4 *)D_01B00DC0[0]);
            timed_effect_ring_update(&D_01B00F78);
        }
    }

    if (AtelGetEffectFlag(2) != 0) {
        func_01B02C58(0x20, 0x1C);
        func_01B02C18(D_01B03928, D_01B01088.w00);
        timed_effect_ring_update(&D_01B01088);
    }

    if (AtelGetEffectFlag(3) != 0) {
        func_01B02C58(0x20, 0x1D);
        func_01B02C18(D_01B03938, D_01B01198.w00);
        timed_effect_ring_update(&D_01B01198);
    }

    if (AtelGetEffectFlag(4) != 0) {
        func_01B02C58(0x20, 0x1E);
        func_01B02C18(D_01B03948, D_01B012A8.w00);
        timed_effect_ring_update(&D_01B012A8);
    }

    if (AtelGetEffectFlag(5) != 0) {
        timed_effect_ring_end_quiet(&D_01B00E68);
        timed_effect_ring_end_quiet(&D_01B00F78);
        timed_effect_ring_end_quiet(&D_01B01088);
        timed_effect_ring_end_quiet(&D_01B01198);
        timed_effect_ring_end_quiet(&D_01B012A8);
        func_01B02BC0(D_01B03958, D_01B00E60);
        MsEffectTerminate(D_01B006C0);
        return 1;
    } else {
        D_01B00E60++;
    }

    return 1;
}
