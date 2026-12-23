#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
#include "externs.h"
extern int op_oef2_tex_clut_cue_check(s32);

extern u8 D_01B00940[];

typedef struct {
    void *p00;
    u8 *p04;
} Ctx69D8;

void jecht_shot_impact_burst_task(Ctx69D8 *a0) {
    union {
        Args6 p;
        struct {
            u8 pad[0x10];
            Args6 q;
        } u;
    } arg;
    void *tmp;
    u8 *s = a0->p04;

retry:
    switch (*(u32 *)(s + 0x1C)) {
        case 0:
            *(s32 *)(s + 0x18) = 0xB0;
            (*(u32 *)(s + 0x1C))++;
            /* fallthrough */
        case 1:
            if (*(s32 *)(s + 0x18) <= 0) {
                (*(u32 *)(s + 0x1C))++;
            }
            break;
        case 2:
            *(float *)(s + 0x4C) *= 0.5f;
            if (*(float *)(s + 0x4C) <= 1.0f) {
                *(u32 *)(s + 0x1C) = 10;
            }
            break;
        case 10:
            op_oef2_tex_clut_cue_multi(D_01B0070C, 11, 20, 2);
            {
                u32 st = *(u32 *)(s + 0x1C);
                *(u32 *)(s + 0x1C) = st + 1;
            }
            /* fallthrough */
        case 11:
            if (op_oef2_tex_clut_cue_check(2) == 0) {
                u8 *s1 = s + 0x50;
                u8 *s2 = s + 0x1D0;
                arg.p.a = s1;
                arg.p.b = D_01B00BB0;
                func_01B10B58(&arg.p);

                {
                    float f1 = 1.0f;
                    register Args6 *q __asm__("$2") = &arg.u.q; /* DEBT(REG): pin to match ee-gcc register allocation */
                    float f0 = 15.75f;
                    __asm__ volatile("" : "+f"(f0) : "r"(q)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    {
                        void *e = D_01B00940;
                        void *c = *(void **)(s + 0x1AC);
                        void *d = *(void **)(s + 0x1C0);
                        Args6 *a0q = q;
                        __asm__ volatile("" : "+r"(a0q)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        *(volatile float *)(s + 0x78) = f1;
                        *(float *)(s + 0x7C) = f0;
                        q->b = D_01B00BB0;
                        arg.u.q.c = c;
                        arg.u.q.d = d;
                        q->e = e;
                        arg.u.q.f = s1;
                        *(volatile float *)(s + 0x70) = f1;
                        *(volatile float *)(s + 0x74) = f1;
                        arg.u.q.a = s2;
                        func_01B12B10(a0q);
                    }
                }

                arg.p.a = s + 0x420;
                arg.p.b = D_01B00BF0;
                arg.p.c = s2;
                arg.p.d = D_01B17EB4;
                arg.p.e = D_01B17E88;
                arg.p.f = (void *)4;
                func_01B15AE8(&arg.p);

                (*(u32 *)(s + 0x1C))++;
            }
            break;
        case 12:
            *(u32 *)(s + 0x1C) = 10000;
            goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
        case 10000: {
            u32 f = *(u32 *)(s + 0x408) & 4;
            if (f & *(u32 *)(s + 0x508)) {
                tmp = a0->p00;
                EgoListItm_unlink(&tmp);
                *(u32 *)(s + 0x1C) = 20000;
            }
            break;
        }
    }
    (*(s32 *)(s + 0x18))--;
}
