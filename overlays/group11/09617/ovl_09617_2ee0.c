#include "common.h"
#include "ovl_resident.h"
#include "externs.h"


extern s32 D_01B00710[][5];

typedef struct {
    void *p00;
    u8 *p04;
} Ctx2EE0;

void triumphant_grasp_caster_motion_task(Ctx2EE0 *a0) {
    u8 pad[0x10];
    void *tmp0;
    void *tmp1;
    u8 *s = a0->p04;
    (void)pad;

retry:
    switch (*(u32 *)(s + 0x18)) {
        case 0:
            MsEffectSetMotion(*(s32 *)(*(u8 **)(s + 0x2C) + 0x54), D_01B00710[*(s32 *)(s + 0x24)][0]);
            {
                u32 st = *(u32 *)(s + 0x18);
                *(u32 *)(s + 0x18) = st + 1;
            }
            break;
        case 1:
            if (MsEffectCheckMotion(*(s32 *)(*(u8 **)(s + 0x2C) + 0x54)) != 0) {
                MsEffectSetMotion(*(s32 *)(*(u8 **)(s + 0x2C) + 0x54), D_01B00710[*(s32 *)(s + 0x24)][1]);
                *(s32 *)(s + 0x1C) = 69;
                (*(u32 *)(s + 0x18))++;
            }
            break;
        case 2:
            if (*(s32 *)(s + 0x1C) <= 0) {
                *(u32 *)(s + 0x18) = 10;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 10:
            MsEffectSetMotion(*(s32 *)(*(u8 **)(s + 0x2C) + 0x54), D_01B00710[*(s32 *)(s + 0x24)][2]);
            {
                u32 st = *(u32 *)(s + 0x18);
                *(u32 *)(s + 0x18) = st + 1;
            }
            break;
        case 11:
            if (MsEffectCheckMotion(*(s32 *)(*(u8 **)(s + 0x2C) + 0x54)) != 0) {
                MsEffectSetMotion(*(s32 *)(*(u8 **)(s + 0x2C) + 0x54), D_01B00710[*(s32 *)(s + 0x24)][3]);
                *(s32 *)(s + 0x1C) = 30;
                (*(u32 *)(s + 0x18))++;
            }
            break;
        case 12:
            if (*(s32 *)(s + 0x1C) <= 0) {
                *(u32 *)(s + 0x18) = 10000;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 10000:
            MsEffectSetMotion(*(s32 *)(*(u8 **)(s + 0x2C) + 0x54), D_01B00710[*(s32 *)(s + 0x24)][4]);
            {
                u32 st = *(u32 *)(s + 0x18);
                *(u32 *)(s + 0x18) = st + 1;
            }
            break;
        case 10001:
            if (MsEffectCheckMotion(*(s32 *)(*(u8 **)(s + 0x2C) + 0x54)) != 0) {
                tmp0 = *(void **)(s + 0x2C);
                func_01B05A70(&tmp0);
                MsEffectEndMotion(*(s32 *)(*(u8 **)(s + 0x2C) + 0x54), 0);
                tmp1 = a0->p00;
                EgoListItm_unlink(&tmp1);
                *(u32 *)(s + 0x18) = 20000;
            }
            break;
    }

    if ((*(s32 *)(s + 0x20))++ >= 40) {
        if (*(float *)(s + 0x1A4) > *(float *)(s + 0x28)) {
            *(float *)(s + 0x1A4) -= 0.15f;
            if (*(float *)(s + 0x1A4) <= *(float *)(s + 0x28)) {
                *(float *)(s + 0x1A4) = *(float *)(s + 0x28);
            }
        }
    }
    (*(s32 *)(s + 0x1C))--;
}
