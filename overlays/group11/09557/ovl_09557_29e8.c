#include "common.h"

#include "ovl_resident.h"
typedef struct {
    void *task;
    u8 *work;
} TaskArg29E8;

typedef struct {
    u8 pad00[0x18];
    u32 state;
    s32 timer;
    float cur;
    float total;
    u8 pad28[8];
    float base[4];
    float delta[4];
    u8 *chr;
    u8 *posNode;
} Work29E8;

extern void MsEffectEndMotion(s32, s32);
extern void func_01B057B0(void *);
extern void EgoListItm_unlink(void *);

void camisade_cindy_anim_task(TaskArg29E8 *s2) {
    float sp0[4];
    void *m10[1];
    void *m14[1];
    Work29E8 *s0 = (Work29E8 *)s2->work;
    u8 *s1 = s0->chr;

    switch (s0->state) {
    case 0:
        MsEffectSetMotion(*(s32 *)(s1 + 0x54), 184);
        s0->state++;
        break;
    case 1:
        if (MsEffectCheckMotion(*(s32 *)(s1 + 0x54)) != 0) {
            MsEffectSetMotion(*(s32 *)(s1 + 0x54), 185);
            s0->state++;
        }
        break;
    case 2:
        break;
    case 10:
        MsEffectSetMotion(*(s32 *)(s1 + 0x54), 186);
        s0->state++;
        break;
    case 11:
        if (MsEffectCheckMotion(*(s32 *)(s1 + 0x54)) != 0) {
            MsEffectSetMotion(*(s32 *)(s1 + 0x54), 187);
            s0->state++;
        }
        break;
    case 12:
        break;
    case 30:
        MsEffectSetMotion(*(s32 *)(s1 + 0x54), 188);
        s0->state++;
        break;
    case 31:
        if (MsEffectCheckMotion(*(s32 *)(s1 + 0x54)) != 0) {
            MsEffectSetMotion(*(s32 *)(s1 + 0x54), 189);
            s0->state++;
        }
        break;
    case 32:
        break;
    case 10000:
        MsEffectSetMotion(*(s32 *)(s1 + 0x54), 181);
        s0->state++;
        break;
    case 10001:
        if (MsEffectCheckMotion(*(s32 *)(s1 + 0x54)) != 0) {
            float t = (float)MsEffectSetMotion(*(s32 *)(s1 + 0x54), 182);
            s0->cur = t;
            s0->total = t;
            sceVu0SubVector(s0->delta, s0->posNode + 0x20, s0->base);
            s0->state++;
        }
        break;
    case 10002:
        s0->cur -= 1.0f;
        sceVu0ScaleVector(sp0, s0->delta, s0->cur / s0->total);
        sceVu0AddVector(s0->posNode + 0x20, s0->base, sp0);
        if (MsEffectCheckMotion(*(s32 *)(s1 + 0x54)) != 0) {
            MsEffectSetMotion(*(s32 *)(s1 + 0x54), 183);
            s0->state++;
        }
        break;
    case 10003:
        if (MsEffectCheckMotion(*(s32 *)(s1 + 0x54)) != 0) {
            MsEffectEndMotion(*(s32 *)(s1 + 0x54), 0);
            m10[0] = s1;
            func_01B057B0(m10);
            m14[0] = s2->task;
            EgoListItm_unlink(m14);
            s0->state = 20000;
        }
        break;
    }
    s0->timer--;
}
