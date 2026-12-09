#include "common.h"
#include "vu0.h"

typedef struct {
    float f[4];
} VecF;

typedef union {
    float f[4];
    s32 w[4];
    u_long128 q;
} Vec6C38;

/* Scene object: an effect node whose transform vector sits at 0x20. */
typedef struct {
    u8 pad00[0x20];
    Vec6C38 v20;
} Obj6C38;

typedef union {
    void *p;
} Msg1;

typedef struct {
    u8 pad00[0x58];
    void *chr;
    u8 pad5C[0xA0 - 0x5C];
} Actor6C38;

/* DEBT(TYPE): Integer zero/constant stores go through (s32 *) casts of the float vector; a union view
 * here lets the scheduler pin them against the message stores and breaks the original order. */
typedef struct {
    u8 pad00[0x20];
    VecF v20;
} Node30;

typedef struct {
    s32 w[4];
} VecI;

typedef struct {
    u8 pad00[0x20];
    VecF v20;
} ElemF;

typedef struct {
    u8 pad00[0x20];
    VecI v20;
} ElemI;

typedef struct {
    Node30 n00;                 /* 0x000 */
    Node30 n30;                 /* 0x030 */
    Node30 n60;                 /* 0x060 */
    ElemF a090[4];              /* 0x090 */
    ElemF a150[4];              /* 0x150 */
    ElemF a210[4];              /* 0x210 */
    ElemI a2D0[4];              /* 0x2D0 */
    ElemI a390[4];              /* 0x390 */
    u8 a450[4][0x150];          /* 0x450 */
    struct {
        u8 pad00[0x27];
        u8 b27;
    } a990[4];                  /* 0x990 */
    Node30 nA30;                /* 0xA30 */
    Node30 nA60;                /* 0xA60 */
    u8 nA90[0xBE0 - 0xA90];     /* 0xA90 */
    u8 nBE0[0xCE0 - 0xBE0];     /* 0xBE0 */
    u8 nCE0[0xDE0 - 0xCE0];     /* 0xCE0 */
    u8 nDE0[0xF30 - 0xDE0];     /* 0xDE0 */
    Node30 nF30;                /* 0xF30 */
    Node30 nF60;                /* 0xF60 */
    u8 padF90[0x2B78 - 0xF90];
    u32 state;                  /* 0x2B78 */
    float time;                 /* 0x2B7C */
    float timer;                /* 0x2B80 */
    s32 index;                  /* 0x2B84 */
    s32 frames;                 /* 0x2B88 */
} Work6C38;

typedef struct {
    void *f00;
    Work6C38 *work;
} Arg6C38;

typedef struct {
    void *a;
    void *b;
    s32 c;
    u8 d;
} MsgBB48;

typedef struct {
    void *a;
    void *b;
    void *c;
    s16 d;
    s16 e;
    void *f;
} Msg9640;

extern s32 D_01B00730;
extern void *D_01B00734;
extern Obj6C38 D_01B00860;
extern u8 D_01B008B0[];
extern u8 D_01B008C0[];
extern u8 D_01B008F0[];
extern u8 D_01B00890[];
extern s32 D_01B00B18;
extern u8 D_01B00B20[];
extern u8 D_01B00B40[];
extern u8 D_01B00B60[];
extern u8 D_01B00DA0[];
extern u8 D_01B00DE0[];
extern u8 D_01B011D0[];
extern u8 D_01B01320[][36];
extern u8 D_01B01370[][1024];
extern u8 D_01B01B70[][60];
extern u8 D_01B01BF0[][64];
extern Obj6C38 D_01B01CA0[];
extern u8 D_01B01E50[][64];
extern u8 D_01B01EF0[];
extern void *D_01B01F24;
extern Obj6C38 D_01B01F30;
extern Obj6C38 D_01B01F90;
extern u8 D_01B01FC0[];
extern void *D_01B020EC;
extern u8 D_01B02090[];
extern Obj6C38 D_01B02110;
extern Obj6C38 D_01B02140;
extern u8 D_01B02170[];
extern u8 D_01B022F0[];
extern Actor6C38 D_01B02440[2];
extern u8 D_01B026C0[];
extern struct { u8 pad[0x2C]; u32 f2C; } D_01B026F8, D_01B02730;
extern u8 D_01B17380[];
extern void *D_01B173AC;

extern void *func_0013B0F8(s32);
extern void Ch_GetPos(void *, float *, float *, float *);
extern void Ch_ResetMotion(void *);
extern s32 graphicLevelGetNameHash(void *, s32);
extern void Ch_MotionSetHokan(void *, s32);
extern s32 Ch_GetWaitMotion(void *);
extern s32 op_oef2_sound_cue_check(s32);
extern void *op_oef2_a_get(void *, s32, s32);
extern void func_0014D3F0(s32, s32, void *);
extern u32 func_001ACEA0(void);
extern float func_001ACED8(void);
extern s32 func_002D02E8(s32, s32, s32, s32);
extern void func_002DD0B0(void *, void *);

extern void func_01B099B8(void *);
extern void func_01B09640(void *);
extern void func_01B09A20(void *);
extern void func_01B0A118(void *);
extern void func_01B0B330(void *);
extern void func_01B0B448(void *);
extern void func_01B0B6E8(void *);
extern void func_01B0BB48(void *);
extern void func_01B0F5A0(void *);
extern void func_01B0F6E8(void *);
extern void func_01B10020(void *);
extern void func_01B10168(void *);
extern void func_01B10588(void *);
extern void func_01B10680(void *);
extern void func_01B10C48(void *);
extern void func_01B10D40(void *);
extern void func_01B11310(void *);
extern void func_01B118C8(void *);
extern void func_01B119C0(void *);
extern void func_01B12760(void *);
extern void func_01B14018(void *);
extern void func_01B14110(void *);
extern void func_01B14740(void *);
extern void func_01B14778(void *);
extern void func_01B14FE8(void *);
extern void func_01B15140(void *);
extern void func_01B16040(void *);

#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL4(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d) { void *m[4]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; name(m); }
#define DEF_CALL6(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d, void *e, void *f) { void *m[6]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; m[4] = e; m[5] = f; name(m); }

DEF_CALL2(func_01B0B330)
DEF_CALL2(func_01B0B448)
DEF_CALL2(func_01B0B6E8)
DEF_CALL2(func_01B0F5A0)
DEF_CALL2(func_01B10020)
DEF_CALL2(func_01B11310)
DEF_CALL2(func_01B118C8)
DEF_CALL2(func_01B14740)
DEF_CALL4(func_01B10588)
DEF_CALL4(func_01B10C48)
DEF_CALL4(func_01B14018)
DEF_CALL6(func_01B12760)
DEF_CALL6(func_01B14778)
DEF_CALL6(func_01B14FE8)

static __inline__ void call_func_01B0BB48(void *a, void *b, s32 c, u8 d)
{
    MsgBB48 m;
    m.c = c;
    m.d = d;
    m.a = a;
    m.b = b;
    func_01B0BB48(&m);
}

static __inline__ void call_func_01B09640(void *a, void *b, void *c, s16 d, s16 e, void *f)
{
    Msg9640 m;
    m.a = a;
    m.f = f;
    m.c = c;
    m.b = b;
    m.d = d;
    m.e = e;
    func_01B09640(&m);
}

static __inline__ void call_func_01B09A20(void *a, void *b, void *c)
{
    void *m[3];
    m[0] = a;
    m[2] = c;
    m[1] = b;
    func_01B09A20(m);
}

/* Tier 1.5: dst.xyz = src.xyz through vf1/vf2, dst.w kept. */
#define VU0_6C38_COPY_XYZ(dst, src) \
    __asm__ volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvmove.xyz $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" \
        : : "r"(dst), "r"(src) : "memory")

void func_01B06C38(Arg6C38 *arg)
{
    Work6C38 *w = arg->work;
    s32 i;
    float t;
    float u;
    s32 n;

    t = w->time + (1.0f / 30.0f);
    u = w->timer + (1.0f / 30.0f);
    n = w->frames + 1;
    w->time = t;
    w->timer = u;
    w->frames = n;

again:
    switch (w->state) {
    case 0:
        w->state = 100;
        goto again;

    case 100:
        call_func_01B14778(D_01B026C0, D_01B00B20, D_01B00DE0, &D_01B00860, D_01B00734, 0);
        call_func_01B14740(D_01B026C0, 0);
        call_func_01B0F5A0(&w->nA30, D_01B00B20);
        Ch_GetPos(func_0013B0F8(22), &w->nA30.v20.f[0], &w->nA30.v20.f[1], &w->nA30.v20.f[2]);
        w->nA30.v20.f[3] = 1.0f;
        call_func_01B0F5A0(&w->nA60, D_01B00B20);
        w->nA60.v20.f[0] = 1.0f;
        w->nA60.v20.f[1] = 1.0f;
        w->nA60.v20.f[2] = 1.0f;
        w->nA60.v20.f[3] = 1.0f;
        call_func_01B12760(w->nA90, D_01B00B20, D_01B008F0, &w->nA30, D_01B008C0, &w->nA60);
        call_func_01B14FE8(w->nBE0, D_01B00B40, w->nA90, D_01B173AC, D_01B17380, (void *)5);
        w->frames = 0;
        w->state++;
        break;

    case 101:
        if (w->frames < 25) {
            break;
        }
        func_0014D3F0(7, 1, op_oef2_a_get(D_01B00734, 5, 0));
        w->state++;
        break;

    case 102:
        if (w->frames < 85) {
            break;
        }
        w->time = 0.0f;
        w->state = 90;
        goto again;

    case 90:
        call_func_01B0F5A0(&w->nF30, D_01B00B20);
        func_002DD0B0(&w->nF30.v20, D_01B00DA0);
        call_func_01B0F5A0(&w->nF60, D_01B00B20);
        w->nF60.v20.f[0] = 1.0f;
        w->nF60.v20.f[3] = 0.9f;
        w->nF60.v20.f[1] = 1.0f;
        w->nF60.v20.f[2] = 1.0f;
        call_func_01B12760(w->nDE0, D_01B00B20, D_01B008F0, &w->nF30, D_01B008C0, &w->nF60);
        call_func_01B14FE8(w->nCE0, D_01B00B40, w->nDE0, D_01B173AC, D_01B17380, (void *)4);
        D_01B00B18 = 90;
        w->state++;

    case 91:
        if (w->time < 2.2f) {
            break;
        }
        {
            call_func_01B0BB48(&D_01B02440[1], D_01B00B20, 21, 1);
            Ch_ResetMotion(D_01B02440[1].chr);
            call_func_01B0B330(&D_01B02440[1], 0);
            call_func_01B0B448(&D_01B02440[1], D_01B01FC0);
            graphicLevelGetNameHash(D_01B02440[1].chr, 0);
            call_func_01B0B6E8(&D_01B02440[1], (void *)0x300F1002);
            Ch_MotionSetHokan(D_01B02440[1].chr, 0);
            call_func_01B118C8(&w->n60, &D_01B01F90);
            ((s32 *)w->n60.v20.f)[0] = 0;
            ((s32 *)w->n60.v20.f)[1] = 1024;
            ((s32 *)w->n60.v20.f)[2] = 0;
            call_func_01B10020(w, &D_01B01F30);
            ((s32 *)w->n00.v20.f)[0] = 0;
            ((s32 *)w->n00.v20.f)[2] = 0;
            ((s32 *)w->n00.v20.f)[3] = 0;
            w->n00.v20.f[1] = 3.0f;
            call_func_01B10020(&w->n30, w);
            w->n30.v20.f[1] = 0.45000002f;
            ((s32 *)w->n30.v20.f)[0] = 0;
            ((s32 *)w->n30.v20.f)[2] = 0;
            ((s32 *)w->n30.v20.f)[3] = 0;
            for (i = 0; i < 2; i++) {
                call_func_01B0F5A0(&D_01B01CA0[i], D_01B00B20);
                D_01B01CA0[i].v20.f[1] = 81250.0f;
                D_01B01CA0[i].v20.f[3] = 1.0f;
                call_func_01B10588(D_01B01BF0[i], D_01B00B20, &D_01B01CA0[i], D_01B01EF0);
                call_func_01B10C48(D_01B01E50[i], D_01B00B20, &D_01B01CA0[i], D_01B01FC0);
                call_func_01B09640(D_01B01B70[i], D_01B00B20, D_01B01370[i], 64, 16, D_01B01E50[i]);
                call_func_01B09A20(D_01B01320[i], D_01B00B40, D_01B01B70[i]);
                *(s16 *)(D_01B01320[i] + 32) = i * 3 + 4;
            }
            D_01B01CA0[0].v20.f[0] = -6000.0f;
            D_01B01CA0[0].v20.f[2] = 3000.0f;
            D_01B01CA0[1].v20.f[0] = 4000.0f;
            D_01B01CA0[1].v20.w[2] = 0;
            w->state = 20;
            w->index = 0;
            w->frames = 0;
            w->timer = 0.0f;
        }

    case 20:
        if (w->index < 4 && w->timer >= 0.17f) {
            u32 r = func_001ACEA0();

            call_func_01B0F5A0(&w->a090[w->index], D_01B00B20);
            func_002DD0B0(&w->a090[w->index].v20, D_01B02090);
            ((float *)&w->a090[w->index])[9] += 320.0f;
            call_func_01B0F5A0(&w->a150[w->index], D_01B00B20);
            func_002DD0B0(&w->a150[w->index].v20, D_01B008B0);
            ((float *)&w->a150[w->index])[9] = 2.0f;
            ((float *)&w->a150[w->index])[11] = 0.0f;
            call_func_01B11310(&w->a2D0[w->index], D_01B00B20);
            ((s32 *)&w->a2D0[w->index])[8] = 0x8000;
            ((s32 *)&w->a2D0[w->index])[9] = r & 0xFFFF;
            ((s32 *)&w->a2D0[w->index])[10] = 0;
            call_func_01B118C8(&w->a390[w->index], &w->a2D0[w->index]);
            ((s32 *)&w->a390[w->index])[8] = 0;
            ((s32 *)&w->a390[w->index])[9] = (r & 0x400) + 512;
            ((s32 *)&w->a390[w->index])[10] = 0;
            call_func_01B10020(&w->a210[w->index], &w->a150[w->index]);
            func_002DD0B0(&w->a210[w->index].v20, &D_01B00860.v20);
            ((float *)&w->a210[w->index])[11] = (func_001ACED8() - 0.99f) * 0.0004f + 0.0001f;
            call_func_01B12760(w->a450[w->index], D_01B00B20, D_01B008F0, &w->a090[w->index], &w->a2D0[w->index], &w->a150[w->index]);
            call_func_01B14018(&w->a990[w->index], D_01B00B40, w->a450[w->index], op_oef2_a_get(D_01B00734, 4, 0));
            w->a990[w->index].b27 = 64;
            w->timer = 0.0f;
            w->index++;
        }
        if (Ch_GetWaitMotion(D_01B02440[1].chr)) {
            break;
        }
        {
            void *m32[1];
            void *m36[1];
            void *m40[1];
            void *m44[1];
            void *m48[1];
            void *m52[1];

            D_01B00B18 = 10;
            {
                float *dst = D_01B01F30.v20.f;
                float *src = D_01B00860.v20.f;

                VU0_6C38_COPY_XYZ(dst, src);
            }
            D_01B01F30.v20.f[1] += -200.0f;
            D_01B01F24 = &D_01B00860;
            D_01B020EC = D_01B00DE0;
            call_func_01B0B6E8(&D_01B02440[1], (void *)0x300F1003);
            Ch_MotionSetHokan(D_01B02440[1].chr, 0);
            for (i = 0; i < 4; i++) {
                /* DEBT(FAKE): An extra use of i keeps gcc from reversing this loop into a count-down. */
                __asm__("" : : "r"(i));
                m32[0] = &w->a990[i];
                func_01B14110(m32);
            }
            for (i = 0; i < 2; i++) {
                /* DEBT(FAKE): Extra uses of i keep the loop counting up and let the D_01B01320 base hoist out of it. */
                __asm__("" : : "r"(i));
                __asm__("" : : "r"(i));
                m36[0] = &D_01B01CA0[i];
                func_01B0F6E8(m36);
                m40[0] = D_01B01BF0[i];
                func_01B10680(m40);
                m44[0] = D_01B01E50[i];
                func_01B10D40(m44);
                m48[0] = D_01B01B70[i];
                func_01B099B8(m48);
                m52[0] = D_01B01320[i];
                func_01B0A118(m52);
            }
            w->timer = 0.0f;
            w->frames = 0;
            w->state = 30;
        }
        break;

    case 30:
        w->state = 31;
        break;

    case 31:
        if (D_01B02140.v20.f[1] <= D_01B01F30.v20.f[1]) {
            Msg1 m56[1];

            D_01B01F30.v20.w[1] = 0;
            ((s32 *)w->n30.v20.f)[1] = 0;
            ((s32 *)w->n00.v20.f)[1] = 0;
            func_002DD0B0(&w->nF30.v20, D_01B00B60);
            w->nF30.v20.f[1] -= 0.1f;
            w->nF60.v20.f[3] = 0.2f;
            m56[0].p = w->nCE0;
            func_01B15140(m56);
            call_func_01B14FE8(w->nCE0, D_01B00B40, w->nDE0, D_01B173AC, D_01B17380, (void *)1);
            call_func_01B14778(&D_01B026F8, D_01B00B20, w->nDE0, &D_01B00860, D_01B00734, (void *)1);
            D_01B026F8.f2C |= 6;
            call_func_01B14740(&D_01B026F8, 0);
            D_01B00B18 = 100;
            w->state++;
        }
        break;

    case 32:
        if (((s32 *)w->n60.v20.f)[1] >= 0) {
            ((s32 *)w->n60.v20.f)[1] -= 64;
            break;
        }
        if (Ch_GetWaitMotion(D_01B02440[1].chr)) {
            break;
        }
        {
            Msg1 m60[1];

            m60[0].p = &w->n60;
            func_01B119C0(m60);
            D_01B01F30.v20.f[1] -= D_01B02110.v20.f[1] * 150.0f;
            ((s32 *)w->n00.v20.f)[1] = 0;
            w->n30.v20.f[1] = -0.009f;
            call_func_01B0B6E8(&D_01B02440[1], (void *)0x300F1000);
            Ch_MotionSetHokan(D_01B02440[1].chr, 0);
            call_func_01B14778(&D_01B02730, D_01B00B20, w->nDE0, &D_01B00860, D_01B00734, (void *)2);
            D_01B02730.f2C |= 6;
            call_func_01B14740(&D_01B02730, 0);
            D_01B00B18 = 20;
            w->state = 40;
            w->timer = 0.0f;
        }
        break;

    case 40:
        if (w->timer < 1.6f) {
            break;
        }
        {
            Msg1 m64[1];
            Msg1 m68[1];

            m64[0].p = &w->n30;
            func_01B10168(m64);
            w->n00.v20.f[1] = -0.7f;
            m68[0].p = w->nCE0;
            func_01B15140(m68);
            call_func_01B14FE8(w->nCE0, D_01B00B40, w->nDE0, D_01B173AC, D_01B17380, (void *)3);
            w->state = 50;
        }

    case 50:
        if (op_oef2_sound_cue_check(2)) {
            break;
        }
        w->state = 200;
        break;

    case 200:
        graphicLevelGetNameHash(D_01B02440[0].chr, 0);
        call_func_01B0B6E8(&D_01B02440[0], (void *)0x3007105A);
        Ch_MotionSetHokan(D_01B02440[0].chr, 0);
        w->state++;
        w->frames = 0;
        w->timer = 0.0f;
        break;

    case 201:
        if (w->frames < 2) {
            break;
        }
        D_01B00B18 = 60;
        w->state = 202;
        break;

    case 202:
        {
            Msg1 m72[1];

            call_func_01B12760(D_01B011D0, D_01B00B20, D_01B008F0, D_01B022F0, D_01B02170, D_01B00890);
            ((s32 *)w->n00.v20.f)[1] = 0;
            {
                float *d = (float *)&D_01B01F30;

                D_01B020EC = (void *)D_01B011D0;
                /* DEBT(TYPE): Zeroed as an int through the float view to keep the original store order. */
                *(s32 *)&D_01B01F90.v20.f[1] = 0;
                d[8] = D_01B02110.v20.f[0] + D_01B02110.v20.f[0];
                d[10] = D_01B02110.v20.f[2] * 15.0f;
                D_01B01F24 = D_01B00860.pad00;
                d[9] = D_01B02110.v20.f[1] * -317.0f;
            }
            call_func_01B0B6E8(&D_01B02440[1], (void *)0x300F1001);
            Ch_MotionSetHokan(D_01B02440[1].chr, 0);
            w->nF60.v20.f[3] = 0.35f;
            m72[0].p = w->nCE0;
            func_01B15140(m72);
            call_func_01B14FE8(w->nCE0, D_01B00B40, w->nDE0, D_01B173AC, D_01B17380, (void *)2);
            func_002D02E8(D_01B00730, 12, 12, 2);
            w->state++;
        }

    case 203:
        if (w->timer < 2.0f) {
            break;
        }
        D_01B00B18 = 70;
        w->state++;

    case 204:
        if (w->timer < 4.3f) {
            break;
        }
        w->n00.v20.f[2] = -0.4f;
        w->n00.v20.f[1] = -1.0f;
        w->state = 70;
        break;

    case 70:
        w->state = 71;
        w->timer = 0.0f;

    case 71:
        D_01B00B18 = 80;
        w->state++;

    case 72:
        if (Ch_GetWaitMotion(D_01B02440[0].chr)) {
            break;
        }
        if (op_oef2_sound_cue_check(2)) {
            break;
        }
        call_func_01B0B6E8(&D_01B02440[0], (void *)0x3007105B);
        Ch_MotionSetHokan(D_01B02440[0].chr, 0);
        D_01B00B18 = 110;
        w->state = 80;
        break;

    case 80:
        w->state = 81;
        w->timer = 0.0f;

    case 81:
        if (w->timer < 4.0f) {
            break;
        }

    case 10000:
        {
            Msg1 m76[1];

            D_01B00B18 = 10000;
            m76[0].p = arg->f00;
            func_01B16040(m76);
        }
        break;
    }
}
