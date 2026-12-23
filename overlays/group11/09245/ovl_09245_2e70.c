#include "effect_character.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x18];
    u32 state;
    EgoChr *p1C;
    u8 pad20[0x08];
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x08];
    int timer;
    u8 pad48[0x04];
    u8 sub4C[0x20];
} Ctx2E70;

typedef struct {
    void *p00;
    Ctx2E70 *ctx;
} Arg2E70;

typedef struct {
    u8 pad00[0x20];
    int v20[4];
    u8 pad30[0x50];
    int w80;
    int w84;
    int w88;
} Obj1000;

typedef struct {
    u8 pad00[0x20];
    float v20[4];
    u8 sub30[0x24];
    float f54;
} Obj1260;

typedef struct {
    void *p00;
    void *p04;
} Cmd2_09245_2e70;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    void *p0C;
    void *p10;
    void *p14;
} Cmd6_09245_2e70;

typedef struct {
    void *p00;
    int w04;
    float f08;
    float f0C;
    float f10;
    float f14;
    int w18;
} Cmd44D0;

extern void *D_01B00668;
extern Obj1000 D_01B01000;
extern Obj1260 D_01B01260;
extern u8 D_01B01470[];
extern u8 D_01B01B00[];
extern u8 D_01B01E50[];
extern u8 D_01B01F50[];
extern u8 D_01B020B0[];

extern void MsEffectSetSpeed(int, int);
extern void EgoChrDraw_mark_done(void *);
extern void EgoShake_start(void *);
extern void func_01B091B8(void *);
extern void func_01B0B728(void *);
extern void func_01B0B760(void *);
extern void func_01B0BFD0(void *);
extern void EgoListItm_unlink(void *);

typedef union {
    Cmd2_09245_2e70 c2;
    Cmd6_09245_2e70 c6;
    Cmd44D0 c44d0;
    struct {
        u8 pad00[0x10];
        Cmd6_09245_2e70 c6_10;
        u8 pad28[0x08];
    } s;
} StackCmd_09245;

void heave_launch_task(Arg2E70 *arg)
{
    StackCmd_09245 sc;
    void *p30;
    void *p34;
    Ctx2E70 *ctx = arg->ctx;

retry:
    switch (ctx->state) {
    case 0:
        {
            float t = ctx->f34 - ctx->f30;
            ctx->f34 = t;
            D_01B01000.w84 += 0x2000;
            D_01B01260.f54 -= ctx->f28 * t;
            D_01B01000.w80 = -(int)((1.0f - t) * 32768.0f);
            if (ctx->f34 < 0.0f) {
                ctx->f28 = 0.0f;
                D_01B01000.w80 = -0x8000;
                ctx->timer = 0;
                {
                    u32 st0 = ctx->state;
                    ctx->state = st0 + 1;
                }
            }
        }
        break;

    case 1:
        if (ctx->timer >= 10) {
            u8 *a48;
            sc.c2.p00 = &D_01B01260;
            a48 = D_01B00A48;
            sc.c2.p04 = a48;
            func_01B08CE8(&sc.c2);

            D_01B01260.v20[0] = 1.0f;
            D_01B01260.v20[1] = 1.0f;
            D_01B01260.v20[2] = 1.0f;
            D_01B01260.v20[3] = 1.0f;

            sc.c2.p00 = &D_01B01000;
            sc.c2.p04 = a48;
            func_01B091B8(&sc.c2);

            {
                Cmd6_09245_2e70 *c = &sc.s.c6_10;
                D_01B01000.v20[0] = 0;
                D_01B01000.v20[1] = 0;
                D_01B01000.v20[2] = 0;
                c->p00 = D_01B01470;
                c->p04 = a48;
                c->p08 = D_01B00820;
                c->p0C = D_01B01260.sub30;
                c->p10 = &D_01B01000;
                c->p14 = &D_01B01260;
                func_01B09E70(c);
            }

            sc.c6.p00 = D_01B01F50;
            sc.c6.p04 = D_01B00A68;
            sc.c6.p08 = D_01B01470;
            sc.c6.p0C = D_01B0E3BC;
            sc.c6.p10 = D_01B0E390;
            sc.c6.p14 = (void *)3;
            func_01B0BFD0(&sc.c6);

            ctx->state++;
        }
        /* fallthrough */
    case 2:
        D_01B01260.f54 -= ctx->f28;
        D_01B01000.w84 += 0x2000;
        ctx->f28 -= 0.4f;
        if (D_01B01260.f54 >= ctx->f2C) {
            {
                void *b1b00 = D_01B01B00;
                sc.c6.p00 = D_01B01E50;
                sc.c6.p04 = D_01B00A68;
                sc.c6.p08 = b1b00;
                sc.c6.p0C = D_01B0E3BC;
                sc.c6.p10 = D_01B0E390;
                sc.c6.p14 = 0;
                func_01B0BFD0(&sc.c6);
            }

            MsEffectSetSpeed(ctx->p1C->id, 0);

            sc.c44d0.p00 = D_01B00FC0;
            sc.c44d0.w04 = 0;
            sc.c44d0.f08 = 1.0f;
            sc.c44d0.f0C = 0.3f;
            sc.c44d0.f10 = 10.0f;
            sc.c44d0.f14 = 20.0f;
            sc.c44d0.w18 = 1;
            EgoShake_start(&sc.c44d0);

            sc.c6.p00 = D_01B020B0;
            sc.c6.p04 = D_01B00A48;
            sc.c6.p08 = D_01B01B00;
            sc.c6.p0C = D_01B00790;
            sc.c6.p10 = D_01B00668;
            sc.c6.p14 = (void *)1;
            func_01B0B760(&sc.c6);

            sc.c2.p00 = D_01B020B0;
            sc.c2.p04 = 0;
            func_01B0B728(&sc.c2);

            sc.c6.p00 = ctx->sub4C;
            sc.c6.p04 = D_01B00A48;
            sc.c6.p08 = D_01B01B00;
            sc.c6.p0C = D_01B00790;
            sc.c6.p10 = D_01B00668;
            sc.c6.p14 = (void *)2;
            func_01B0B760(&sc.c6);

            sc.c2.p00 = ctx->sub4C;
            sc.c2.p04 = 0;
            func_01B0B728(&sc.c2);

            ctx->timer = 0;
            ctx->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        if (ctx->timer >= 40) {
            D_01B01000.w80 = 0;
            D_01B01000.w84 = 0;
            D_01B01000.w88 = 0;
            D_01B01260.f54 = ctx->f38;
            MsEffectSetSpeed(ctx->p1C->id, 0x100);
            MsEffectSetMotion(ctx->p1C->id, 0x38);
            MsSetDamage(D_01B00670, ctx->p1C->id, 2);
            {
                u32 st = ctx->state;
                ctx->timer = 0;
                ctx->state = st + 1;
            }
        }
        break;

    case 10001:
        if (ctx->timer >= 24) {
            p30 = D_01B02050;
            EgoChrDraw_mark_done(&p30);
            p34 = arg->p00;
            EgoListItm_unlink(&p34);
        }
        break;
    }

    ctx->timer++;
}
