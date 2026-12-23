#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad000[0x2C8];
    u8 u2C8[0x27];
    u8 u2EF;
    u8 pad2F0[0x210];
    u8 pad500[0x20];
    float f520;
    float f524;
    float f528;
    u8 pad52C[0x18];
    u16 u544;
    u16 pad546;
    u16 u548;
    u8 pad54A[0x16];
    s16 s560;
    u8 pad562[0xE];
    u8 u570[0x100];
    u8 u670[0x20];
    u_long128 q690;
    u8 u6A0[0x20];
    u32 w6C0;
    u32 w6C4;
    u32 w6C8;
    u32 pad6CC;
    u8 u6D0[0x150];
    float f820;
} Work09222;

typedef struct {
    void *p00;
    Work09222 *p04;
} Arg8_09222_1f00;

typedef struct {
    u8 pad00[0x20];
    u32 w20;
    u32 w24;
    u32 w28;
} Data880_09222_1f00;

extern void *D_01B00410;
extern Data880_09222_1f00 D_01B00880;
extern u_long128 D_01B00A80;
extern u8 D_01B00C70[];
extern u8 D_01B00E50[];

extern void func_01B0C458(void *);

void seed_cannon_shot_task(Arg8_09222_1f00 *ctx)
{
    u32 pad00[12];
    union {
        void *m30[6];
        struct {
            u32 pad[4];
            void *m40[6];
        } s40;
    } u;
    void *m60;
    void *m64;
    Work09222 *w = ctx->p04;
    float *sub = (float *)((u8 *)w + 0x500);

    w->f820 += (1.0f / 30.0f);
    if (w->f820 >= 3.0f) {
        w->s560 = 2;
    }

    switch (w->s560) {
    case 0:
        if (w->u548 == 0) {
            break;
        }
        /* fallthrough */
    case 1:
        {
            void **p = u.m30;
            u8 *u670 = w->u670;
            register u8 *d7f8 __asm__("$18") = D_01B007F8; /* DEBT(REG): pin to match ee-gcc register allocation */
            u8 *u6a0;
            u8 *u6d0;

            p[0] = u670;
            p[1] = d7f8;
            func_01B06D88(p);

            u6a0 = w->u6A0;
            u6d0 = w->u6D0;
            p[0] = u6a0;
            {
                u_long128 *qa = &D_01B00A80;
                p[1] = d7f8;
                w->q690 = *qa;
            }
            func_01B08DF0(p);

            {
                register Data880_09222_1f00 *d880 __asm__("$5") = &D_01B00880; /* DEBT(REG): pin to match ee-gcc register allocation */
                u8 *d5d0 = D_01B005D0;
                register u8 *dc70 __asm__("$7") = D_01B00C70; /* DEBT(REG): pin to match ee-gcc register allocation */
                void **p2 = u.s40.m40;
                w->w6C0 = d880->w20;
                u.s40.m40[3] = u670;
                {
                    u32 t = d880->w24;
                    u.s40.m40[0] = u6d0;
                    t += 0x8000;
                    p2[2] = d5d0;
                    w->w6C4 = t;
                }
                u.s40.m40[4] = u6a0;
                p2[5] = dc70;
                p2[1] = d7f8;
                w->w6C8 = d880->w28;
                func_01B0AAA8(p2);
            }

            {
                register void *fc __asm__("$6") = D_01B0F6FC; /* DEBT(REG): pin to match ee-gcc register allocation */
                u8 *u570;
                register u8 *f6d0 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
                p[1] = D_01B00818;
                u570 = w->u570;
                f6d0 = D_01B0F6D0;
                u.m30[0] = u570;
                u.m30[2] = u6d0;
                u.m30[3] = fc;
                p[4] = f6d0;
                u.m30[5] = (void *)0;
                func_01B0D330(p);
            }

            {
                void *d410 = D_01B00410;
                register u8 *b20 __asm__("$3") = D_01B00B20; /* DEBT(REG): pin to match ee-gcc register allocation */
                register s32 one __asm__("$5") = 1; /* DEBT(REG): pin to match ee-gcc register allocation */
                register u8 *e50 __asm__("$17") = D_01B00E50; /* DEBT(REG): pin to match ee-gcc register allocation */
                sub[8] *= -0.2f;
                sub[10] *= -0.2f;
                p[1] = d7f8;
                p[2] = b20;
                p[3] = D_01B00540;
                u.m30[4] = d410;
                ((s32 *)p)[5] = one;
                u.m30[0] = e50;
                func_01B0CAC0(p);

                u.m30[0] = e50;
                u.m30[1] = (void *)0;
                func_01B0CA88(p);
            }

            MsSetDamage(D_01B00418, -5, 0);
            {
                s16 two = 2;
                w->s560 = two;
            }
        }
        break;
    case 2:
        if (w->u544 != 0) {
            w->u2EF -= 0x10;
            if (w->u2EF == 0) {
                m60 = w->u2C8;
                func_01B0C458(&m60);
                m64 = ctx->p00;
                EgoListItm_unlink(&m64);
            }
        }
        break;
    }
}
