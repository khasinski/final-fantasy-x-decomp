#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x18];
    u32 state18;
    u8 pad1C[0x2B4];
} Sub45A8;

typedef struct {
    u8 pad00[0x18];
    u32 state18;
    int timer1C;
    int cnt20;
    void *p24;
    u8 pad28[0x08];
    u8 sub30[0x20];
    float f50;
    float f54;
    float f58;
    float f5C;
    float f60;
    float f64;
    float f68;
    float f6C;
    u8 pad70[0x20];
    u8 sub90[0x2C];
    u32 wBC;
    u8 padC0[0x10];
    Sub45A8 sub[12];
} Obj45A8;

typedef struct {
    void *p00;
    Obj45A8 *p04;
} Ctx45A8;

extern void *D_01B00780;
extern u8 D_01B008B0[];

extern void func_01B04428(void *, void *, float);
extern void func_01B05B08(void *);
extern void func_01B06A90(void *);
extern void func_01B0CE10(void *);
extern void func_01B0CE48(void *);

void func_01B045A8(Ctx45A8 *a0)
{
    register float t __asm__("$f2"); /* DEBT(REG): pin to match ee-gcc allocation */
    register float r_f3_1 __asm__("$f3"); /* DEBT(REG): pin to match ee-gcc allocation */
    float v00[4];
    float v10[4];
    union {
        struct {
            void *p00;
            void *p04;
            void *p08;
            void *p0C;
        } s20;
        struct {
            void *p00;
            int w04;
            void *p08;
        } m6a90;
        struct {
            void *p00;
            float f04;
            int w08;
        } m5b08;
        struct {
            u8 pad[0x10];
            void *p00;
            void *p04;
            void *p08;
            void *p0C;
            void *p10;
            void *p14;
        } s30;
    } u20;
    void *arg50;
    void *arg54;
    Obj45A8 *s = a0->p04;
    register int id __asm__("$3"); /* DEBT(REG): pin to match ee-gcc allocation */

    switch (s->state18) {
    case 0:
        {
            void **q = (void **)&u20;
            void *p24 = s->p24;
            Sub45A8 *p0;
            Sub45A8 *p1;
            Sub45A8 *p2;
            Sub45A8 *p3;
            u8 *sub30;
            u8 *sub90;
            id = 0x70;
            u20.s20.p08 = v00;
            u20.s20.p00 = p24;
            ((s32 *)q)[1] = id;
            func_01B06A90(q);

            p0 = &s->sub[0];
            p1 = &s->sub[1];
            p2 = &s->sub[2];
            p3 = &s->sub[3];
            sub30 = s->sub30;
            sub90 = s->sub90;
            v10[3] = 1.0f;

            v10[0] = v00[0] + (func_001ACED8() - 0.99f) * 50.0f;
            v10[1] = v00[1] + (func_001ACED8() - 0.99f) * 50.0f;
            {
                float z = v00[2] + (-60.0f) + func_001ACED8() * 40.0f;
                float *vp10 = v10;
                v10[2] = z;
                func_01B04428(p0, vp10, func_001ACED8());

                v10[0] = v00[0] + (func_001ACED8() - 0.99f) * 50.0f;
                v10[1] = v00[1] - (func_001ACED8() - 0.99f) * 50.0f;
                v10[2] = v00[2] + (-60.0f) + func_001ACED8() * 40.0f;
                func_01B04428(p1, vp10, func_001ACED8());

                v10[0] = v00[0] - (func_001ACED8() - 0.99f) * 50.0f;
                v10[1] = v00[1] - (func_001ACED8() - 0.99f) * 50.0f;
                v10[2] = v00[2] + (-60.0f) + func_001ACED8() * 40.0f;
                func_01B04428(p2, vp10, func_001ACED8());

                v10[0] = v00[0] - (func_001ACED8() - 0.99f) * 50.0f;
                v10[1] = v00[1] + (func_001ACED8() - 0.99f) * 50.0f;
                v10[2] = v00[2] + (-60.0f) + func_001ACED8() * 40.0f;
                func_01B04428(p3, vp10, func_001ACED8());
            }

            u20.s20.p00 = sub30;
            q[1] = D_01B00B88;
            func_01B05900(q);

            {
                float c128 = 128.0f;
                float c0 = 0.0f;
                int one = 1;
                s->f58 = c128;
                s->f54 = c128;
                s->f50 = c128;
                s->f5C = c128;
                s->f68 = c0;
                s->f64 = c0;
                s->f6C = c128;
                s->f60 = c0;
                t = 0.1f;
                u20.s20.p00 = sub30;
                ((float *)q)[1] = t;
                ((s32 *)q)[2] = one;
                func_01B05B08(q);

                {
                    void **p = (void **)&u20.s30.p00;
                    u20.s30.p10 = D_01B00780;
                    p[1] = D_01B00B68;
                    p[2] = D_01B00940;
                    p[3] = D_01B008B0;
                    u20.s30.p00 = sub90;
                    u20.s30.p14 = 0;
                    func_01B0CE48(p);
                }

                {
                    u32 w = s->wBC;
                    u20.s20.p00 = sub90;
                    s->wBC = w | 6;
                    u20.s20.p04 = 0;
                    func_01B0CE10(q);
                }
            }

            s->cnt20 = 4;
            s->timer1C = 60;
            s->state18++;
        }
        break;

    case 1:
        if (s->timer1C <= 0) {
            void **q = (void **)&u20;
            void *p24 = s->p24;
            id = 0x70;
            u20.s20.p08 = v00;
            u20.s20.p00 = p24;
            ((s32 *)q)[1] = id;
            func_01B06A90(q);

            v00[0] += func_001ACED8() * 50.0f + (-75.0f);
            v00[1] += func_001ACED8() * 50.0f + (-75.0f);
            v00[2] += func_001ACED8() * 50.0f + (-75.0f);
            v10[0] = 1.0f;
            func_01B04428(&s->sub[s->cnt20], v00, func_001ACED8() + 0.3f);

            {
                float c96 = 96.0f;
                float c0 = 0.0f;
                float c128 = 128.0f;
                s->f58 = c96;
                s->f54 = c96;
                s->f5C = c128;
                s->f68 = c0;
                s->f64 = c0;
                s->f50 = c96;
                s->f60 = c0;
                s->f6C = c128;
                r_f3_1 = 0.1f;
                u20.s20.p00 = s->sub30;
                ((float *)q)[1] = r_f3_1;
                q[2] = (void *)1;
                func_01B05B08(q);
            }

            s->cnt20++;
            s->timer1C = 15;
            s->state18++;
        }
        break;

    case 2:
        if (s->timer1C <= 0) {
            void **q = (void **)&u20;
            void *p24 = s->p24;
            id = 0x70;
            u20.s20.p08 = v00;
            u20.s20.p00 = p24;
            ((s32 *)q)[1] = id;
            func_01B06A90(q);

            v00[0] += func_001ACED8() * 50.0f + (-75.0f);
            v00[1] += func_001ACED8() * 50.0f + (-75.0f);
            v00[2] += func_001ACED8() * 50.0f + (-75.0f);
            v10[0] = 1.0f;
            func_01B04428(&s->sub[s->cnt20], v00, func_001ACED8() + 0.3f);

            {
                float c96 = 96.0f;
                float c0 = 0.0f;
                float c128 = 128.0f;
                s->f58 = c96;
                s->f54 = c96;
                s->f5C = c128;
                s->f68 = c0;
                s->f64 = c0;
                s->f50 = c96;
                s->f60 = c0;
                s->f6C = c128;
                r_f3_1 = 0.1f;
                u20.s20.p00 = s->sub30;
                ((float *)q)[1] = r_f3_1;
                q[2] = (void *)1;
                func_01B05B58(q);
            }

            s->state18 = 10;
            s->timer1C = func_001ACEA0() % 8 + 8;
        }
        break;

    case 10:
        if (s->timer1C <= 0) {
            int idx = s->cnt20 % 12;
            if (s->sub[idx].state18 == 20000) {
                void **q = (void **)&u20;
                u20.s20.p00 = s->p24;
                q[1] = (void *)0x70;
                u20.s20.p08 = v00;
                func_01B06A90(q);

                v00[0] += func_001ACED8() * 50.0f + (-75.0f);
                v00[1] += func_001ACED8() * 50.0f + (-75.0f);
                v00[2] += func_001ACED8() * 50.0f + (-75.0f);
                func_01B04428(&s->sub[idx], v00, func_001ACED8() - 0.99f);

                s->cnt20++;
                s->timer1C = func_001ACEA0() % 8 + 1;
            }
        }
        break;

    case 10000:
        arg50 = a0->p00;
        func_01B0E710(&arg50);
        arg54 = a0->p00;
        func_01B0E6E8(&arg54);
        s->state18 = 20000;
        break;
    }

    s->timer1C--;
}
