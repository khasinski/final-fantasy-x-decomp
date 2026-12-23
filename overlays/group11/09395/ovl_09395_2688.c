#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 raw[0x80];
} Slot2688;

extern void *D_01B00788;
extern u8 D_01B00910[];
extern u8 D_01B009D8[];
extern Slot2688 D_01B00B10[];
extern s32 D_01B01004;
extern float D_01B01010[4];
extern struct Chr *D_01B011F4;

extern void *Ch_Allocate(s32);
extern void Ch_SetMotionType(void *, s32);
extern void Ch_SetFieldMode(void *, s32);
extern void Ch_SetGravMode(void *, s32);
extern void effect_sys_motion_seq_init(void *, void *, void *);

s32 mega_death_target_part2_close(Slot2688 *a0) {
    s32 idx = a0 - D_01B00B10;

    if (idx > D_01B00F58 - 1) {
        return 1;
    }
    if (D_01B00F60[idx] == 0) {
        return 1;
    }
    g_PppCurrentHeapMgr = D_01B009D8;
    _pppAllFreePObject(a0);
    return 1;
}

s32 mega_death_chr_init(void) {
    float f;

    D_01B01004 = 0;
    if (D_01B00788 == 0) {
        D_01B00788 = Ch_Allocate(0x3015);
        ChN_ReadSystemMGRP(0x3015, 1);
        Ch_SetMotionType(D_01B00788, 1);
        Ch_SetFieldMode(D_01B00788, 1);
        Ch_SetGravMode(D_01B00788, 0);
    }
    f = D_01B00950;
    D_01B00F90[0] = f;
    D_01B00F90[1] = f;
    D_01B00F90[2] = f;
    D_01B00F90[3] = 1.0f;
    D_01B00F80[0] = 0.0f;
    D_01B00F80[1] = 0.0f;
    D_01B00F80[2] = 0.0f;
    D_01B00F80[3] = 0.0f;
    D_01B011F4 = MsGetChrHandle(20);
    effect_sys_motion_seq_init(D_01B01308, D_01B00910, D_01B00788);
    sceVu0CopyVector(D_01B01010, D_01B00F70);
    D_01B01010[1] -= 10.0f;
    D_01B01010[2] -= 10.0f;
    return 1;
}
