#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern void func_01B0D920(void *);
extern void MsEffectEndMotion(s32, s32);

typedef struct {
    void *p00;
    u8 *p04;
} Ctx6FB8;

typedef struct {
    void *a;
    void *b;
} Args2_09621_6fb8;

void jecht_shot_caster_motion_task(Ctx6FB8 *a0) {
    float vec[4];
    Args2_09621_6fb8 arg;
    void *tmp0;
    void *tmp1;
    u8 *s = a0->p04;

retry:
    switch (*(u32 *)(s + 0x28)) {
        case 0:
            sceVu0CopyVector(s, *(u8 **)(*(u8 **)(s + 0x4C) + 0x140) + 0x20);
            *(s32 *)(s + 0x2C) = 30;
            (*(u32 *)(s + 0x28))++;
            /* fallthrough */
        case 1:
            if (*(s32 *)(s + 0x2C) <= 0) {
                MsEffectSetMotion(*(s32 *)(*(u8 **)(s + 0x48) + 0x54), 0xE2);
                {
                    u32 st = *(u32 *)(s + 0x28);
                    *(u32 *)(s + 0x28) = st + 1;
                }
            }
            break;
        case 2:
            if (MsEffectCheckMotion(*(s32 *)(*(u8 **)(s + 0x48) + 0x54)) != 0) {
                *(u32 *)(s + 0x28) = 30;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 30:
            MsEffectSetMotion(*(s32 *)(*(u8 **)(s + 0x48) + 0x54), 0xE3);
            *(s32 *)(s + 0x2C) = 130;
            (*(u32 *)(s + 0x28))++;
            break;
        case 31:
            if (*(s32 *)(s + 0x2C) <= 0) {
                MsEffectSetMotion(*(s32 *)(*(u8 **)(s + 0x48) + 0x54), 0xE4);
                {
                    u32 st = *(u32 *)(s + 0x28);
                    *(u32 *)(s + 0x28) = st + 1;
                }
            }
            break;
        case 32:
            if (MsEffectCheckMotion(*(s32 *)(*(u8 **)(s + 0x48) + 0x54)) != 0) {
                Args2_09621_6fb8 *p = &arg;
                arg.a = *(void **)(s + 0x48);
                p->b = (void *)1;
                func_01B0D610(p);
                *(u32 *)(s + 0x28) = 10;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 10:
            *(u32 *)(s + 0x28) = 11;
            *(s32 *)(s + 0x2C) = 75;
            /* fallthrough */
        case 11:
            if (*(s32 *)(s + 0x2C) <= 0) {
                *(float *)(*(u8 **)(*(u8 **)(s + 0x4C) + 0x140) + 0x24) += 42.5f;
                arg.a = *(void **)(s + 0x48);
                arg.b = 0;
                func_01B0D610(&arg);
                MsEffectSetMotion(*(s32 *)(*(u8 **)(s + 0x48) + 0x54), 0xE5);
                {
                    s32 b = 0x10000;
                    s32 a = -0xE00;
                    *(s32 *)(s + 0x34) = a;
                    *(s32 *)(s + 0x30) = b;
                }
                *(s32 *)(s + 0x38) = *(s32 *)(*(u8 **)(*(u8 **)(s + 0x4C) + 0x148) + 0x24);
                *(float *)(s + 0x40) = 2000.0f;
                *(float *)(s + 0x44) = 1000.0f;
                *(s32 *)(s + 0x2C) = 40;
                (*(u32 *)(s + 0x28))++;
            }
            break;
        case 12:
            if (*(s32 *)(s + 0x2C) <= 0) {
                *(s32 *)(s + 0x30) += *(s32 *)(s + 0x34);
                *(s32 *)(s + 0x34) = (s32)((float)*(s32 *)(s + 0x34) * 0.95f);
                vec[0] = 0.0f;
                vec[1] = *(float *)(s + 0x44);
                vec[2] = *(float *)(s + 0x40);
                vec[3] = 0.0f;
                sceVu0ApplyMatrix(vec, *(u8 **)(s + 0x4C) + 0xA0, vec);
                sceVu0AddVector(*(u8 **)(*(u8 **)(s + 0x4C) + 0x140) + 0x20, *(u8 **)(*(u8 **)(s + 0x4C) + 0x140) + 0x20, vec);
                *(float *)(s + 0x40) *= 0.7f;
                *(float *)(s + 0x44) *= 0.7f;
                if (*(s32 *)(s + 0x30) <= 0) {
                    *(s32 *)(s + 0x2C) = 40;
                    *(s32 *)(s + 0x34) = 40;
                    *(s32 *)(s + 0x30) = 0;
                    *(s32 *)(*(u8 **)(*(u8 **)(s + 0x4C) + 0x148) + 0x24) = *(s32 *)(s + 0x38);
                    (*(u32 *)(s + 0x28))++;
                }
            }
            break;
        case 13:
            *(s32 *)(s + 0x30) += 0x30000 / *(s32 *)(s + 0x34);
            *(s32 *)(*(u8 **)(*(u8 **)(s + 0x4C) + 0x148) + 0x24) = *(s32 *)(s + 0x38) + *(s32 *)(s + 0x30);
            if (*(s32 *)(s + 0x2C) <= 0) {
                (*(u32 *)(s + 0x28))++;
            }
            break;
        case 14:
            if (MsEffectCheckMotion(*(s32 *)(*(u8 **)(s + 0x48) + 0x54)) != 0) {
                Args2_09621_6fb8 *p = &arg;
                arg.a = *(void **)(s + 0x48);
                p->b = (void *)1;
                func_01B0D610(p);
                *(u32 *)(s + 0x28) = 10000;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 10000:
            sceVu0CopyVector(*(u8 **)(*(u8 **)(s + 0x4C) + 0x140) + 0x20, s);
            *(s32 *)(s + 0x2C) = 0x104;
            (*(u32 *)(s + 0x28))++;
            break;
        case 10001:
            if (*(s32 *)(s + 0x2C) <= 0) {
                MsEffectSetMotion(*(s32 *)(*(u8 **)(s + 0x48) + 0x54), 0xE6);
                {
                    u32 st = *(u32 *)(s + 0x28);
                    *(u32 *)(s + 0x28) = st + 1;
                }
            }
            break;
        case 10002:
            if (MsEffectCheckMotion(*(s32 *)(*(u8 **)(s + 0x48) + 0x54)) != 0) {
                tmp0 = *(void **)(s + 0x48);
                func_01B0D920(&tmp0);
                MsEffectEndMotion(*(s32 *)(*(u8 **)(s + 0x48) + 0x54), 0);
                tmp1 = a0->p00;
                EgoListItm_unlink(&tmp1);
                *(u32 *)(s + 0x28) = 20000;
            }
            break;
    }
    (*(s32 *)(s + 0x2C))--;
}
