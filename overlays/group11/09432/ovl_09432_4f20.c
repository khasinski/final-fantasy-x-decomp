#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

struct Chr;

typedef struct {
    u8 pad00[0x18];
    u32 state18;
    int timer1C;
    u8 sub20[0x18];
    u32 w38;
    u8 pad3C[0x2274];
    u8 sub22B0[0x18];
    u32 w22C8;
    u8 pad22CC[0x08];
    u8 sub22D4[0x18];
    u32 w22EC;
    u8 pad22F0[0x20];
    u8 sub2310[0x58];
    struct Chr *w2368;
    u8 pad236C[0x14];
    int w2380;
    u8 pad2384[0x2C];
    u8 sub23B0[0x20];
    u8 sub23D0[0x10];
    u8 sub23E0[0x20];
    u8 sub2400[0x10];
    u8 sub2410[0x20];
    float f2430;
    float f2434;
    float f2438;
    float f243C;
    u8 sub2440[0x20];
    u8 sub2460[0x0C];
    float f246C;
    u8 sub2470[0x20];
    u8 sub2490[0x10];
    u8 sub24A0[0x20];
    float f24C0;
    float f24C4;
    float f24C8;
    float f24CC;
    u8 sub24D0[0x20];
    float f24F0;
    float f24F4;
    float f24F8;
    float f24FC;
    u8 sub2500[0x150];
    u8 sub2650[0x150];
    u8 sub27A0[0x140];
    void *p28E0;
    u8 pad28E4[0x0C];
    u8 sub28F0[0x140];
    void *p2A30;
    u8 pad2A34[0x0C];
    u8 sub2A40[0x100];
    u8 sub2B40[0x100];
    u8 sub2C40[0x100];
    u8 sub2D40[0x20];
    u8 sub2D60[0x10];
    float f2D70;
    float f2D74;
    float f2D78;
    u8 pad2D7C[0x14];
    u8 sub2D90[0x20];
    float f2DB0;
    float f2DB4;
    float f2DB8;
    float f2DBC;
    float f2DC0;
    float f2DC4;
    float f2DC8;
    float f2DCC;
} State4F20;

typedef struct {
    u32 w00;
    State4F20 *st;
} Ctx4F20;

extern void *D_01B0FA7C;

extern s32 Ch_EffectGetEffectLevel(struct Chr *chr);
extern void Ch_EffectSetEffectLevel(struct Chr *, int);
extern void ego_rise_and_drift_start(void *, void *);
extern void ego_spark_shower_start(void *, void *);
extern void ego_actor_motion_start(void *, void *);
extern void func_01B066A0(void *);
extern void func_01B06898(void *);
extern void func_01B06A20(void *);
extern void func_01B06BE0(void *);
extern void func_01B06F28(void *);
extern void func_01B06F98(void *);
extern void func_01B07038(void *);
extern void func_01B07140(void *);
extern void func_01B0A208(void *);
extern void func_01B0A8A0(void *);

void ego_spark_death_scene_task(Ctx4F20 *a0)
{
    State4F20 *st = a0->st;
    union {
        struct {
            void *p00;
            void *p04;
            int w08;
            u8 b0C;
        } s00b;
        struct {
            void *p00;
            float f04;
            int w08;
        } s00f;
        struct {
            void *p00;
            void *p04;
            void *p08;
            void *p0C;
            void *p10;
            void *p14;
        } s00;
        struct {
            u8 pad[0x10];
            void *p00;
            void *p04;
            void *p08;
            void *p0C;
            void *p10;
            void *p14;
        } s10;
    } u00;
    void *arg30;
    void *arg34;
    u32 arg38;

retry:
    switch (st->state18) {
    case 0:
        {
            u8 *p2310 = st->sub2310;
            u8 *p2440 = st->sub2440;
            u8 *p23b0 = st->sub23B0;
            u8 *p2470 = st->sub2470;
            u8 *p2650 = st->sub2650;
            int one = 1;

            u00.s00b.p00 = p2310;
            u00.s00b.p04 = D_01B00B68;
            u00.s00b.w08 = 20;
            u00.s00b.b0C = one;
            func_01B06F98(&u00);

            st->w2380 = one;

            u00.s00.p00 = p2440;
            u00.s00.p04 = D_01B00B68;
            func_01B09D38(&u00);

            u00.s00.p00 = p2310;
            u00.s00.p04 = st->sub2460;
            func_01B06BE0(&u00);

            u00.s00.p00 = p23b0;
            st->f246C = 1.0f;
            u00.s00.p04 = D_01B00B68;
            func_01B0A8A0(&u00);

            u00.s00.p00 = p2310;
            u00.s00.p04 = st->sub23D0;
            func_01B06F28(&u00);

            u00.s00.p00 = p2470;
            u00.s00.p04 = D_01B00B68;
            func_01B09D38(&u00);

            u00.s00.p00 = p2310;
            u00.s00.p04 = st->sub2490;
            func_01B066A0(&u00);

            {
                void **q = (void **)&u00.s10.p00;
                u00.s10.p00 = p2650;
                q[2] = D_01B00940;
                u00.s10.p0C = p2440;
                u00.s10.p10 = p23b0;
                u00.s10.p14 = p2470;
                q[1] = D_01B00B68;
                func_01B0B558(q);
            }

            u00.s00.p00 = st->sub2D40;
            u00.s00.p04 = D_01B00B68;
            u00.s00.p08 = p2650;
            func_01B0A208(&u00);

            st->f2D70 = 2000.0f;
            st->f2D74 = 10000.0f;
            st->f2D78 = 15000.0f;

            u00.s00.p00 = p2310;
            u00.s00.p04 = p2650;
            func_01B06898(&u00);

            Ch_EffectSetEffectLevel(st->w2368, Ch_EffectGetEffectLevel(st->w2368) & ~0x10);
            ego_actor_motion_start(st->sub22B0, p2310);
            ego_spark_shower_start(st->sub20, p2310);
            ego_rise_and_drift_start(st->sub22D4, p2650);

            st->state18 = 20;
            st->timer1C = 30;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 20:
        if (st->timer1C <= 0) {
            st->timer1C = 135;
            st->state18 = 10;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10:
        if (st->timer1C <= 0) {
            u8 *p24d0 = st->sub24D0;
            u8 *p28f0 = st->sub28F0;

            u00.s00.p00 = p24d0;
            u00.s00.p04 = D_01B00B68;
            func_01B09D38(&u00);

            st->f24F8 = 1.0f;
            st->f24FC = 2.0f;

            u00.s00.p04 = D_01B00B68;
            u00.s00.p08 = D_01B00940;
            u00.s00.p0C = st->sub2D40;
            u00.s00.p10 = D_01B00910;
            u00.s00.p14 = p24d0;
            st->f24F4 = 1.0f;
            st->f24F0 = 1.0f;
            u00.s00.p00 = p28f0;
            func_01B0B558(&u00);

            u00.s00.p00 = st->sub2B40;
            u00.s00.p04 = D_01B00B88;
            u00.s00.p08 = p28f0;
            u00.s00.p0C = D_01B0FA7C;
            u00.s00.p10 = D_01B0FA50;
            u00.s00.p14 = (void *)2;
            func_01B0D6B8(&u00);

            st->timer1C = 65;
            st->state18++;
        }
        break;

    case 11:
        if (st->timer1C == 0) {
            u8 *p23e0 = st->sub23E0;
            u8 *p2410 = st->sub2410;
            u8 *p2500 = st->sub2500;
            u8 *p2d90 = st->sub2D90;

            u00.s00.p00 = p23e0;
            u00.s00.p04 = D_01B00B68;
            func_01B09D38(&u00);

            sceVu0CopyVector(st->sub2400, st->sub2D60);

            u00.s00.p00 = p2410;
            u00.s00.p04 = D_01B00B68;
            func_01B09D38(&u00);

            st->f2438 = 1.0f;
            st->f243C = 0.48999998f;

            u00.s00.p04 = D_01B00B68;
            u00.s00.p08 = D_01B00940;
            u00.s00.p0C = p23e0;
            u00.s00.p10 = D_01B00910;
            u00.s00.p14 = p2410;
            st->f2434 = 1.0f;
            st->f2430 = 1.0f;
            u00.s00.p00 = p2500;
            func_01B0B558(&u00);

            u00.s00.p00 = st->sub2A40;
            u00.s00.p04 = D_01B00B88;
            u00.s00.p08 = p2500;
            u00.s00.p0C = D_01B0FA7C;
            u00.s00.p10 = D_01B0FA50;
            u00.s00.p14 = (void *)3;
            func_01B0D6B8(&u00);

            u00.s00.p00 = p2d90;
            u00.s00.p04 = D_01B00B88;
            EgoFlash_init(&u00);

            st->f2DB0 = st->f2DB4 = st->f2DB8 = 96.0f;
            st->f2DBC = 128.0f;
            st->f2DC0 = st->f2DC4 = st->f2DC8 = 0.0f;
            st->f2DCC = 128.0f;

            u00.s00f.p00 = p2d90;
            u00.s00f.f04 = 0.025f;
            u00.s00f.w08 = 1;
            EgoFlash_start_fade_and_detach(&u00);

            Ch_EffectSetEffectLevel(st->w2368, 0);
            st->timer1C = 10;
            st->state18++;
        }
        break;

    case 12:
        if (st->timer1C <= 0) {
            u8 *p24a0 = st->sub24A0;
            u8 *p27a0 = st->sub27A0;

            u00.s00.p00 = p24a0;
            u00.s00.p04 = D_01B00B68;
            func_01B09D38(&u00);

            st->f24C8 = 1.0f;
            st->f24CC = 0.28f;

            u00.s00.p04 = D_01B00B68;
            u00.s00.p08 = D_01B00940;
            u00.s00.p0C = st->sub2D40;
            u00.s00.p10 = D_01B00910;
            u00.s00.p14 = p24a0;
            st->f24C4 = 1.0f;
            st->f24C0 = 1.0f;
            u00.s00.p00 = p27a0;
            func_01B0B558(&u00);

            u00.s00.p00 = st->sub2C40;
            u00.s00.p04 = D_01B00B88;
            u00.s00.p08 = p27a0;
            u00.s00.p0C = D_01B0FA7C;
            u00.s00.p10 = D_01B0FA50;
            u00.s00.p14 = (void *)1;
            func_01B0D6B8(&u00);

            st->state18 = 30;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 30:
        st->state18 = 31;
        st->timer1C = 100;
    case 31:
        if (st->timer1C <= 0) {
            u00.s00.p00 = st->sub2310;
            u00.s00.p04 = 0;
            u00.s00.p08 = (void *)60;
            func_01B06A20(&u00);
            st->timer1C = 90;
            st->state18++;
        }
        break;

    case 32:
        if (st->timer1C <= 0) {
            st->w38 = 10000;
            st->w22EC = 10000;
            sceVu0CopyVector(st->sub2400, st->sub2D60);
            st->state18 = 10000;
            st->p2A30 = st->sub23E0;
            st->p28E0 = st->sub23E0;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        if (st->w22C8 == 20000 && st->w38 == 20000 && st->w22EC == 20000) {
            arg30 = st->sub2310;
            func_01B07140(&arg30);
            arg34 = st->sub2310;
            func_01B07038(&arg34);
            arg38 = a0->w00;
            EgoListItm_unlink(&arg38);
        }
        break;
    }

    st->timer1C--;
}
