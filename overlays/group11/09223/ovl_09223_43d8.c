#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
#include "externs.h"

extern s32 D_01B004DC;
extern s32 D_01B004E0[];

typedef struct {
    void *unk00;
    u8 *unk04;
} Arg43D8;

void seed_burst_seed_task(Arg43D8 *a0) {
    u8 pad[0x30];
    union {
        Args6 p;
        struct {
            u8 pad2[0x10];
            Args6 q;
        } u;
    } arg;
    void *p2;
    u8 *s4 = a0->unk04;
    (void)pad;

    *(float *)(s4 + 0x18) += 1.0f / 30.0f;
    if (*(float *)(s4 + 0x18) >= 1.0f) {
        *(s16 *)(s4 + 0x1C) = 1;
    }
    switch (*(s16 *)(s4 + 0x1C)) {
        case 0:
            if (*(float *)(s4 + 0x18) < 0.02f) {
                break;
            }
            if (*(s16 *)(s4 + 0x1E) != 0) {
                if (D_01B00E14 == 0) {
                    MsSetDamage(D_01B004EC, -5, 0);
                }
            } else if (D_01B00E14 != 0) {
                if (D_01B004DC == 0) {
                    register s32 tmp __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
                    MsSetDamage(D_01B004EC, -5, 0);
                    tmp = D_01B004DC + 1;
                    D_01B004DC = tmp;
                }
            } else {
                MsDamageSetMotion(D_01B004F8, D_01B004E0[MsRnd() & 1], 1);
            }
            if (D_01B00E14 == 0) {
                u8 *s2 = s4 + 0x320;
                u8 *s3;
                Args6 *p = &arg.p;
                arg.p.a = s2;
                p->b = D_01B008C8;
                func_01B05C60(p);
                s3 = s4 + 0x350;
                sceVu0CopyVector(s4 + 0x340, s4 + 0x210);
                {
                    Args6 *q = &arg.u.q;
                    arg.u.q.d = s2;
                    arg.u.q.a = s3;
                    q->b = D_01B008C8;
                    q->c = D_01B006A0;
                    q->e = D_01B00DE0;
                    q->f = D_01B00DB0;
                    func_01B08CB0(q);
                }
                {
                    void *d = D_01B0D1F4;
                    void *e = D_01B0D1C8;
                    register void *a __asm__("$3") = s4 + 0x220; /* DEBT(REG): pin to match ee-gcc register allocation */
                    p->b = D_01B008E8;
                    arg.p.a = a;
                    arg.p.c = s3;
                    arg.p.d = d;
                    p->e = e;
                    arg.p.f = 0;
                    func_01B0AE10(p);
                }
            }
            *(float *)(s4 + 0x1F0) *= -0.01f;
            *(float *)(s4 + 0x1F8) *= -0.01f;
            *(s16 *)(s4 + 0x1C) = 1;
            /* fallthrough */
        case 1:
            p2 = a0->unk00;
            EgoListItm_unlink(&p2);
            break;
    }
}
