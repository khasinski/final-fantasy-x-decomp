#include "p8_particle_setup.h"
#include "common.h"
#include "ovl_resident.h"

typedef struct {
    void *p0;
    void *p4;
} Msg2F60;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    union {
        float f;
        P8PppCfg *config;
    } u0C;
    union {
        float f;
        void *p;
    } u10;
    union {
        float f;
        s32 w;
    } u14;
    void *p18;
    float f1C;
    void *p20;
    u8 pad24[0xC];
} Args30;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    void *p0C;
    void *p10;
    s32 w14;
} MsgE198;

extern u8 D_01B00A48[];
extern u8 D_01B00A68[];
extern struct Oef2Hdr *D_01B00640;
extern struct HeapMgr D_01B10530;
extern P8PppCfg *D_01B1055C;

extern void EgoShake_start(void *);
extern void func_01B0E198(void *);
struct AtelRumbleBank;
extern void EgoListItm_unlink(void *);

void camisade_charge_burst_task(Msg2F60 *a0) {
    u8 pad00[0x10];
    Args30 a10;
    void *a40[4];
    u8 *s1 = (u8 *)a0->p4;
    (void)pad00;

loop:
    switch (*(u32 *)(s1 + 0x18)) {
    case 0:
        *(s32 *)(s1 + 0x1C) = 38;
        *(s32 *)(s1 + 0x18) += 1;
        /* fallthrough */
    case 1:
        if (*(s32 *)(s1 + 0x1C) > 0) {
            break;
        }
        {
            Args30 *p;
            float f3 = 3.0f;
            float f1;
            Args30 *a0_arg;
            void *p00;
            p = &a10;
            a10.p04 = 0;
            p00 = D_01B00A68;
            a10.p08 = 0;
            f1 = 1.0f;
            a0_arg = p;
            p->u10.f = f3;
            p->u0C.f = f1;
            p->u14.f = f1;
            {
                float f15 = 15.0f;
                *(void *volatile *)&a10.p18 = 0;
                a10.p00 = p00;
                *(volatile float *)&p->f1C = f15;
            }
            a10.p20 = 0;
            EgoShake_start(a0_arg);
        }
        {
            MsgE198 *p = (MsgE198 *)&a10;
            a10.p00 = s1 + 0x200;
            *(volatile void **)&p->p04 = D_01B00A48;
            a10.p08 = s1 + 0x20;
            /* DEBT(ORDER): Keep the config store between the two packet pointer stores. */
            *(P8PppCfg **)&a10.u0C = D_01B1055C;
            *(volatile void **)&p->p10 = &D_01B10530;
            p->w14 = 3;
            func_01B0E198(p);
        }
        TkSetVibrateStream(7, 0, op_oef2_a_get(D_01B00640, 5, 0));
        *(s32 *)(s1 + 0x18) += 1;
        break;
    case 2:
        if (*(u32 *)(s1 + 0x2E8) & 4) {
            *(s32 *)(s1 + 0x18) = 10000;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 10000:
        a40[0] = a0->p0;
        EgoListItm_unlink(a40);
        *(s32 *)(s1 + 0x18) = 20000;
        break;
    }
    *(s32 *)(s1 + 0x1C) -= 1;
}
