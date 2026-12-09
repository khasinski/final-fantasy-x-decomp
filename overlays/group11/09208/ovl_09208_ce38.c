/* Group 11 effect 09208. State controller at 0x01B0CE38. */
#include "common.h"
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    float f1C;      /* 0x1C */
    float f20;      /* 0x20 */
    float f24;      /* 0x24 */
    float f28;      /* 0x28 */
    float f2C;      /* 0x2C */
    u8 pad30[4];
    s32 f34;        /* 0x34 */
    s32 f38;        /* 0x38 */
    s32 f3C;        /* 0x3C */
} ObjCE38;

typedef struct {
    void *node;
    ObjCE38 *obj;
} EffectUpdate;

typedef union {
    void *p[6];
    int w[6];
    float f[6];
    u8 b[24];
} CallMsg;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[4];
    void *p40;
    u8 pad44[0x0C];
} Obj8FE0; /* size 0x50 */

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
} Obj9230;

typedef struct {
    u8 pad00[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad2C[4];
} Obj9560; /* size 0x30 */

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 pad40[0x20];
    float f60;
    float f64;
} Obj8CC0;

typedef struct {
    u8 pad00[0x20];
    float f20[4];
    float f30;
    float f34;
    s32 w38;
} Obj70C0;

typedef struct {
    u8 pad00[0x114];
    int id;
    u8 pad118[0x290 - 0x118];
} Entry7240;

typedef struct {
    Entry7240 entries[9];
    u8 pad[0x1720 - 9 * 0x290];
    int count;
} Table7240;

extern float func_001ACED8(void);
extern int func_001AF358(void);
extern int func_001B4E18(int);
extern void func_001B5810(int, int);
extern u8 *func_001E4F58(int, int *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCF48(void *, void *);
extern void func_002DD0B0(void *, void *);

extern void func_01B0C710(void *, void *);
extern void func_01B10380(void *);
extern void func_01B10C40(void *);
extern void func_01B10C60(void *);
extern void func_01B10CE0(void *);
extern void func_01B10CF8(void *);
extern void func_01B10EA0(void *);
extern void func_01B10F30(void *);
extern void func_01B11080(void *);
extern void func_01B11110(void *);
extern void func_01B11220(void *);
extern void func_01B11820(void *);
extern void func_01B11F68(void *);
extern void func_01B11FF0(void *);
extern void func_01B125C0(void *);
extern void func_01B12628(void *);
extern void func_01B138D8(void *);
extern void func_01B13BB0(void *);
extern void func_01B13CC8(void *);
extern void func_01B13D38(void *);
extern int func_01B17790(void *);
extern void func_01B17C60(void *);
extern void func_01B182F8(void *);
extern void func_01B18FB0(void *);
extern void func_01B1CFE0(void *);

extern int D_01B00904;
extern u8 D_01B00A20[];
extern u8 D_01B00A50[];
extern u8 D_01B00AB0[];
extern u8 D_01B00D10[];
extern u8 D_01B00D10_b[];
extern u8 D_01B00D30[];
extern u8 D_01B070C0[];
extern u8 D_01B07100[];
extern u8 D_01B07100_b[];
extern u8 D_01B07100_c[];
extern u8 D_01B07100_d[];
extern u8 D_01B07100_e[];
extern Table7240 D_01B07240;
extern u8 D_01B08C00[];
extern u8 D_01B08CC0[];
extern u8 D_01B08EA0[];
extern Obj8FE0 D_01B08FE0[2];
extern u8 D_01B09140[];
extern u8 D_01B09140_b[];
extern u8 D_01B09140_c[];
extern Obj9230 D_01B09230;
extern Obj9560 D_01B09560[2];
extern u8 D_01B09DA0[];
extern u8 D_01B09DA0_b[];
extern u8 D_01B09EF0[];
extern u8 D_01B09EF0_b[];
extern u8 D_01B0B9D8[];
extern float D_01B1E338;

void func_01B0CE38(EffectUpdate *update)
{
    struct {
        float mtx[16];      /* 0x00 */
        float vec[4];       /* 0x40 */
        u8 pad50[0x20];     /* 0x50 */
        union {
            CallMsg m0;     /* 0x70 */
            struct {
                u8 pad[0x10];
                CallMsg m1; /* 0x80 */
            } s;
            u8 pad_all[0x30];
        } u;
    } frame;
    int count;          /* 0xA0 */
    void *m2;           /* 0xA4 */
    void *m3;           /* 0xA8 */
    void *m4;           /* 0xAC */
    void *m5;           /* 0xB0 */
    void *m6;           /* 0xB4 */

    Obj9560 *p9560 = &D_01B09560[0];
    Obj9230 *p9230 = &D_01B09230;
    Obj8FE0 *p8fe0 = &D_01B08FE0[0];
    u8 *p8ea0 = D_01B08EA0;
    u8 *sp3 = D_01B00A50;
    u8 *p8cc0 = D_01B08CC0;
    Table7240 *p7240 = &D_01B07240;
    u8 *p70c0 = D_01B070C0;
    Obj9560 *p9590 = p9560 + 1;
    Obj9230 *p9230b = p9230 + 1;
    ObjCE38 *obj = update->obj;
    Obj8FE0 *p9030 = p8fe0 + 1;

#define R1(x) __asm__("" : : "r"(x)) /* DEBT(FAKE): Repeat empty register uses to reproduce the allocator weighting in this controller. */
#define R10(x) __asm__("" : : "r"(x), "r"(x), "r"(x), "r"(x), "r"(x), "r"(x), "r"(x), "r"(x), "r"(x), "r"(x)) /* DEBT(FAKE): Repeat empty register uses to reproduce the allocator weighting in this controller. */
#define R50(x) R10(x); R10(x); R10(x); R10(x); R10(x) /* DEBT(FAKE): Repeat empty register uses to reproduce the allocator weighting in this controller. */

    switch (obj->state) {
    case 0:
        obj->state++;
        break;
    case 1:
        break;
    case 100: {
        u8 *p;
        int i;
        int j;
        int n;
        u8 *d10;
        register CallMsg *m0_101 __asm__("$17"); /* DEBT(REG): Keep m0_101 in $17 to reproduce the original callee-saved register allocation. */

        {
            register u8 *tv0 __asm__("$2") = (u8 *)0x01B00000; /* DEBT(REG): Keep tv0 in $2 to reproduce the original temporary-register allocation. */
            u8 *tv1;
            int w;
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
            tv1 = (u8 *)0x01B00000;
            __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
            d10 = tv0 + 0xD10;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `d10 = tv0 + 0xD10`. */
            m0_101 = &frame.u.m0;
            __asm__("" : "+r"(m0_101)); /* DEBT(ORDER): Keep m0_101 live in a register at this instruction boundary. */
            w = *(int *)(tv1 + 0x904);
            arg0 = m0_101;
            __asm__("" : "+r"(arg0)); /* DEBT(ORDER): Keep arg0 live in a register at this instruction boundary. */
            m0_101->p[1] = d10;
            frame.u.m0.w[2] = w;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.w[2] = w`. */
            frame.u.m0.p[0] = p8ea0;
            frame.u.m0.b[12] = 0;
            func_01B13D38(arg0);
        }

        func_01B0C710(D_01B0B9D8, p8ea0);
        R50(obj); R50(obj); R50(obj); R50(obj); R50(obj); R50(obj); R50(obj); R50(obj); R50(obj); R50(obj); /* DEBT(FAKE): Artificial uses weight this pointer during register allocation. */
        R50(p8ea0); R50(p8ea0); R50(p8ea0); /* DEBT(FAKE): Artificial uses weight this pointer during register allocation. */
        R50(p9560); R50(p9560); R10(p9560); R10(p9560); /* DEBT(FAKE): Artificial uses weight this pointer during register allocation. */
        R50(p8fe0); R50(p8fe0); R50(p8fe0); R50(p8fe0); R50(p8fe0); /* DEBT(FAKE): Artificial uses weight this pointer during register allocation. */
        R10(p9230); R10(p9230); R10(p9230); R10(p9230); R10(p9230); R10(p9230); R10(p9230); R10(p9230); R10(p9230); R10(p9230); R10(p9230); /* DEBT(FAKE): Artificial uses weight this pointer during register allocation. */
        __asm__("" : : "g"(p9230b), "g"(sp3)); /* DEBT(ORDER): Preserve scheduling after `R10(p9230); R10(p9230); R10(p9230); R10(p9230); R10(p9230); R10(p9230); R10(p9230); R10(p9230); R10(p9230); R10(p9230); R10(p9230)`. */

        {
            register u8 *ta1 __asm__("$5") = (u8 *)0x01B10000; /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
            m0_101->p[1] = d10;
            ta1 -= 0x6EC0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `ta1 -= 0x6EC0`. */
            arg0 = m0_101;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `arg0 = m0_101`. */
            frame.u.m0.p[0] = ta1;
            func_01B17790(arg0);
        }

        {
            register u8 *tv0 __asm__("$2") = (u8 *)p9230 - 0xD0; /* DEBT(REG): Keep tv0 in $2 to reproduce the original temporary-register allocation. */
            frame.u.m0.p[0] = p8ea0;
            frame.u.m0.p[1] = tv0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[1] = tv0`. */
            func_01B13BB0(m0_101);
        }

        {
            float f0 = 1.0f;
            u8 *tv0;
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            __asm__("" : "+f"(f0)); /* DEBT(ORDER): Keep f0 live in a register at this instruction boundary. */
            tv0 = (u8 *)0x01B10000;
            __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `tv0 = (u8 *)0x01B10000`. */
            tv0 -= 0x6EC0;
            __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
            m0_101->p[1] = d10;
            *(float *)(tv0 + 0x2C) = f0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(tv0 + 0x2C) = f0`. */
            arg0 = m0_101;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `arg0 = m0_101`. */
            frame.u.m0.p[0] = p9560;
            func_01B182F8(arg0);
        }

        frame.u.m0.p[0] = p8ea0;
        frame.u.m0.p[1] = (u8 *)p9560 + 0x20;
        func_01B13CC8(m0_101);

        {
            u8 *ta0 = (u8 *)0x01B10000;
            register u8 *ta1 __asm__("$5"); /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
            u8 *tv1;
            register CallMsg *m1 __asm__("$2"); /* DEBT(REG): Keep m1 in $2 to reproduce the original temporary-register allocation. */
            __asm__("" : "+r"(ta0)); /* DEBT(ORDER): Keep ta0 live in a register at this instruction boundary. */
            ta1 = (u8 *)0x01B10000;
            __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
            ta0 -= 0x6EC0;
            ta1 -= 0x6260;
            __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
            tv1 = (u8 *)0x01B00000;
            __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
            frame.u.s.m1.p[3] = ta0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.s.m1.p[3] = ta0`. */
            m1 = &frame.u.s.m1;
            __asm__("" : "+r"(m1)); /* DEBT(ORDER): Keep m1 live in a register at this instruction boundary. */
            frame.u.s.m1.p[0] = ta1;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.s.m1.p[0] = ta1`. */
            tv1 += 0xAB0;
            ta0 = (u8 *)0x01B00000;
            __asm__("" : "+r"(ta0)); /* DEBT(ORDER): Keep ta0 live in a register at this instruction boundary. */
            m1->p[2] = tv1;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `m1->p[2] = tv1`. */
            ta1 = ta0 + 0xA50;
            __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
            frame.u.s.m1.p[4] = p9560;
            ta0 = (u8 *)m1;
            __asm__("" : "+r"(ta0)); /* DEBT(ORDER): Keep ta0 live in a register at this instruction boundary. */
            m1->p[1] = d10;
            m1->p[5] = ta1;
            func_01B18FB0(ta0);
        }

        {
            int tv0 = 0xB8;
            frame.u.m0.p[0] = p8ea0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[0] = p8ea0`. */
            m0_101->w[1] = tv0;
            func_01B138D8(m0_101);
        }

        {
            register u8 *ta1 __asm__("$5") = (u8 *)0x01B00000; /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            register int w __asm__("$2"); /* DEBT(REG): Keep w in $2 to reproduce the original temporary-register allocation. */
            register u8 *tv0 __asm__("$2"); /* DEBT(REG): Keep tv0 in $2 to reproduce the original temporary-register allocation. */
            __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
            arg0 = m0_101;
            w = *(int *)(ta1 + 0x904);
            m0_101->p[1] = d10;
            frame.u.m0.w[2] = w;
            tv0 = (u8 *)0x01B00000;
            __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
            frame.u.m0.w[3] = 0;
            tv0 += 0x7240;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `tv0 += 0x7240`. */
            frame.u.m0.b[16] = 0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.b[16] = 0`. */
            frame.u.m0.p[0] = tv0;
            func_01B10380(arg0);
        }

        p = func_001E4F58(0x10, &count);
        for (i = 0; i < count; p++, i++) {
            {
                register u8 *p0904 __asm__("$5") = (u8 *)0x01B00000; /* DEBT(REG): Keep p0904 in $5 to reproduce the original argument-register allocation. */
                s32 id = *p;
                __asm__("" : "+r"(p0904)); /* DEBT(ORDER): Keep p0904 live in a register at this instruction boundary. */
                if (id != *(int *)(p0904 + 0x904)) {
                    n = p7240->count;
                    for (j = 0; j < n; j++) {
                        register int step __asm__("$2") = 0x290; /* DEBT(REG): Keep step in $2 to reproduce the original temporary-register allocation. */
                        if (id == ((Entry7240 *)((u8 *)p7240 + j * step))->id) {
                            goto next_i;
                        }
                    }
                    switch (func_001B4E18(id)) {
                    case 0x106A:
                    case 0x10F8:
                    case 0x10FA:
                        break;
                    default:
                        func_001B5810(*p, 0);
                        break;
                    }
                }
            }
        next_i:;
        }
        obj->state++;
        goto case_101_body;
    }
    case 101: {
        register CallMsg *m0_101 __asm__("$17"); /* DEBT(REG): Keep m0_101 in $17 to reproduce the original callee-saved register allocation. */
        m0_101 = &frame.u.m0;
    case_101_body: {
        u8 *d10;
        {
            register u8 *ta0 __asm__("$4") = (u8 *)0x01B00000; /* DEBT(REG): Keep ta0 in $4 to reproduce the original argument-register allocation. */
            __asm__("" : "+r"(ta0)); /* DEBT(ORDER): Keep ta0 live in a register at this instruction boundary. */
            frame.u.m0.p[0] = p9230;
            d10 = ta0 + 0xD10;
            m0_101->p[1] = d10;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `m0_101->p[1] = d10`. */
            func_01B17790(m0_101);
        }

        {
            register u8 *ta1 __asm__("$5") = (u8 *)0x01B20000; /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
            float f0;
            float f3;
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            register float f1 __asm__("$f1"); /* DEBT(REG): Keep f1 in $f1 to reproduce the original temporary-register allocation. */
            register float f2 __asm__("$f2"); /* DEBT(REG): Keep f2 in $f2 to reproduce the original temporary-register allocation. */
            __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
            f0 = -10.0f;
            f3 = *(float *)(ta1 - 0x1CC8);
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `f3 = *(float *)(ta1 - 0x1CC8)`. */
            arg0 = m0_101;
            f1 = -18.0f;
            f2 = 1.0f;
            m0_101->p[1] = d10;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `m0_101->p[1] = d10`. */
            p9230->f20 = f0;
            p9230->f24 = f1;
            p9230->f28 = f3;
            p9230->f2C = f2;
            frame.u.m0.p[0] = p9590;
            func_01B182F8(arg0);
        }

        p9590->w20 = 0;
        if (func_001AF358() == 0x024F000A) {
            p9590->w24 = -0x3000;
        } else {
            p9590->w24 = -0x2000;
        }

        {
            register u8 *tv0 __asm__("$2") = (u8 *)0x01B00000; /* DEBT(REG): Keep tv0 in $2 to reproduce the original temporary-register allocation. */
            register u8 *tv1 __asm__("$3"); /* DEBT(REG): Keep tv1 in $3 to reproduce the original temporary-register allocation. */
            register u8 *ta1 __asm__("$5"); /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
            frame.u.m0.p[3] = p9230;
            d10 = tv0 + 0xD10;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `d10 = tv0 + 0xD10`. */
            tv1 = (u8 *)0x01B00000;
            __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
            m0_101->p[1] = d10;
            tv0 = tv1 + 0xA50;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `tv0 = tv1 + 0xA50`. */
            frame.u.m0.p[4] = p9590;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[4] = p9590`. */
            ta1 = (u8 *)0x01B10000;
            __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
            m0_101->p[5] = tv0;
            ta1 -= 0x6110;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `ta1 -= 0x6110`. */
            tv0 = (u8 *)0x01B10000;
            __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
            p9590->w28 = 0;
            tv0 -= 0x6260;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `tv0 -= 0x6260`. */
            arg0 = m0_101;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `arg0 = m0_101`. */
            frame.u.m0.p[0] = ta1;
            frame.u.m0.p[2] = tv0;
            func_01B18FB0(arg0);
        }

        {
            register u8 *tv1 __asm__("$3") = (u8 *)0x01B10000; /* DEBT(REG): Keep tv1 in $3 to reproduce the original temporary-register allocation. */
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
            m0_101->p[1] = d10;
            tv1 -= 0x6260;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `tv1 -= 0x6260`. */
            arg0 = m0_101;
            frame.u.m0.p[2] = tv1;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[2] = tv1`. */
            frame.u.m0.p[0] = p9030;
            func_01B17C60(arg0);
        }

        {
            register float z __asm__("$f2") = p9230->f28; /* DEBT(REG): Keep z in $f2 to reproduce the original temporary-register allocation. */
            register u8 *ta1 __asm__("$5") = (u8 *)0x01B10000; /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
            float x;
            register float y __asm__("$f1"); /* DEBT(REG): Keep y in $f1 to reproduce the original temporary-register allocation. */
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            __asm__("" : "+f"(z), "+r"(ta1)); /* DEBT(ORDER): Keep z live in a register at this instruction boundary. */
            x = p9230->f20;
            ta1 -= 0x6110;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `ta1 -= 0x6110`. */
            y = p9230->f24;
            arg0 = m0_101;
            m0_101->p[1] = d10;
            p9030->f30 = x;
            p9030->f34 = y;
            p9030->f38 = z;
            frame.u.m0.p[2] = ta1;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[2] = ta1`. */
            frame.u.m0.p[0] = p8fe0;
            func_01B17C60(arg0);
        }

        {
            register float f0 __asm__("$f0") = -40.0f; /* DEBT(REG): Keep f0 in $f0 to reproduce the original temporary-register allocation. */
            u8 *tv0;
            float f1;
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            __asm__("" : "+f"(f0)); /* DEBT(ORDER): Keep f0 live in a register at this instruction boundary. */
            tv0 = (u8 *)0x01B00000;
            __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
            f1 = 600.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `f1 = 600.0f`. */
            tv0 += 0x7100;
            p8fe0->f38 = f0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p8fe0->f38 = f0`. */
            arg0 = m0_101;
            __asm__("" : "+r"(arg0)); /* DEBT(ORDER): Keep arg0 live in a register at this instruction boundary. */
            p8fe0->f30 = 0.0f;
            p8fe0->f34 = 0.0f;
            m0_101->p[1] = d10;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `m0_101->p[1] = d10`. */
            m0_101->f[2] = f1;
            frame.u.m0.p[0] = tv0;
            func_01B11110(arg0);
        }

        {
            register u8 *tv1 __asm__("$3") = (u8 *)0x01B00000; /* DEBT(REG): Keep tv1 in $3 to reproduce the original temporary-register allocation. */
            void *arg0;
            __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
            arg0 = m0_101;
            __asm__("" : "+r"(arg0)); /* DEBT(ORDER): Keep arg0 live in a register at this instruction boundary. */
            tv1 += 0x7100;
            frame.u.m0.p[1] = NULL;
            frame.u.m0.p[0] = tv1;
            func_01B10CE0(arg0);
        }

        {
            register u8 *ta1 __asm__("$5") = (u8 *)0x01B00000; /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
            frame.u.m0.p[1] = p9030;
            ta1 += 0x7100;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `ta1 += 0x7100`. */
            arg0 = m0_101;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `arg0 = m0_101`. */
            frame.u.m0.p[0] = ta1;
            func_01B10C40(arg0);
        }

        {
            u8 *tv0 = (u8 *)0x01B00000;
            void *arg0;
            __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
            arg0 = m0_101;
            __asm__("" : "+r"(arg0)); /* DEBT(ORDER): Keep arg0 live in a register at this instruction boundary. */
            tv0 += 0x7100;
            frame.u.m0.p[1] = p8fe0;
            frame.u.m0.p[0] = tv0;
            func_01B10C60(arg0);
        }

        obj->f38 = 0;
        obj->state++;
    }
    }
    /* fallthrough */
    case 102:
        if (obj->f38 >= 16) {
            obj->f1C = p8fe0->f38;
            obj->f24 = 10.0f;
            obj->f20 = 10.0f;
            obj->f38 = 0;
            obj->state++;
        }
        break;
    case 103:
        p9030->f34 -= 1.0f;
        p8fe0->f38 = (obj->f1C - obj->f20) + obj->f24;
        obj->f24 *= 0.9f;
        if (obj->f38 >= 20) {
            obj->f38 = 0;
            obj->state = 104;
        }
        break;
    case 104:
        if (obj->f38 >= 10) {
            obj->f38 = 0;
            obj->state++;
        }
        break;
    case 105: {
        CallMsg *m0 = &frame.u.m0;
        frame.u.m0.p[0] = p8cc0;
        m0->p[1] = D_01B00D30;
        m0->p[2] = D_01B00A20;
        m0->p[3] = D_01B00AB0;
        func_01B11F68(m0);

        {
            float f20 = 1.0f;
            register float f0 __asm__("$f0"); /* DEBT(REG): Keep f0 in $f0 to reproduce the original temporary-register allocation. */
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            float f1;
            float f2;
            f0 = 128.0f;
            arg0 = m0;
            __asm__("" : "+r"(arg0)); /* DEBT(ORDER): Keep arg0 live in a register at this instruction boundary. */
            f1 = 96.0f;
            ((Obj8CC0 *)p8cc0)->f30 = f0;
            ((Obj8CC0 *)p8cc0)->f2C = f1;
            f2 = 1.0f / 29.0f;
            frame.u.m0.p[0] = p8cc0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[0] = p8cc0`. */
            m0->f[3] = f2;
            ((Obj8CC0 *)p8cc0)->f28 = f0;
            ((Obj8CC0 *)p8cc0)->f24 = f0;
            ((Obj8CC0 *)p8cc0)->f20 = f0;
            ((Obj8CC0 *)p8cc0)->f38 = f0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `((Obj8CC0 *)p8cc0)->f38 = f0`. */
            ((Obj8CC0 *)p8cc0)->f34 = f0;
            ((Obj8CC0 *)p8cc0)->f3C = 0.0f;
            ((Obj8CC0 *)p8cc0)->f60 = f20;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `((Obj8CC0 *)p8cc0)->f60 = f20`. */
            ((Obj8CC0 *)p8cc0)->f64 = f20;
            frame.u.m0.p[1] = NULL;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[1] = NULL`. */
            m0->f[2] = f2;
            func_01B12628(arg0);

            {
                int tv0;
                register float f0b __asm__("$f0"); /* DEBT(REG): Keep f0b in $f0 to reproduce the original temporary-register allocation. */
                register u8 *ta1 __asm__("$5"); /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
                float f1b;
                float f2b;
                float *tv1;
                register void *arg0b __asm__("$4"); /* DEBT(REG): Keep arg0b in $4 to reproduce the original argument-register allocation. */
                register float f3b __asm__("$f3"); /* DEBT(REG): Keep f3b in $f3 to reproduce the original temporary-register allocation. */
                p9230->f20 = 0.0f;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9230->f20 = 0.0f`. */
                tv0 = -0x1000;
                __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
                f0b = -10.0f;
                __asm__("" : "+f"(f0b)); /* DEBT(ORDER): Keep f0b live in a register at this instruction boundary. */
                ta1 = (u8 *)0x01B00000;
                __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `ta1 = (u8 *)0x01B00000`. */
                f1b = p9230->f20;
                ta1 += 0x7100;
                f2b = -1.0f;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `f2b = -1.0f`. */
                tv1 = frame.vec;
                p8fe0->f38 = f0b;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p8fe0->f38 = f0b`. */
                arg0b = m0;
                __asm__("" : "+r"(arg0b)); /* DEBT(ORDER): Keep arg0b live in a register at this instruction boundary. */
                p9030->f34 = f2b;
                p9030->f38 = f0b;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9030->f38 = f0b`. */
                p9230->f24 = f2b;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9230->f24 = f2b`. */
                p9230->f28 = f0b;
                p9030->f30 = f1b;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9030->f30 = f1b`. */
                f3b = 60.0f;
                p8fe0->f30 = f1b;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p8fe0->f30 = f1b`. */
                p8fe0->f34 = f1b;
                obj->f1C = f3b;
                obj->f20 = f20;
                frame.vec[0] = f1b;
                p9590->w24 = tv0;
                f0b = obj->f1C;
                p9590->w28 = 0;
                frame.vec[1] = f0b;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.vec[1] = f0b`. */
                frame.vec[2] = f1b;
                frame.u.m0.p[0] = ta1;
                m0->p[1] = tv1;
                p9590->w20 = 0;
                func_01B10F30(arg0b);
            }
        }

        obj->state++;
        break;
    }
    case 106: {
        float f0;
        float f1;
        register float f2 __asm__("$f2"); /* DEBT(REG): Keep f2 in $f2 to reproduce the original temporary-register allocation. */
        register float f3 __asm__("$f3"); /* DEBT(REG): Keep f3 in $f3 to reproduce the original temporary-register allocation. */
        register u8 *ta1 __asm__("$5"); /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
        register CallMsg *m0 __asm__("$2"); /* DEBT(REG): Keep m0 in $2 to reproduce the original temporary-register allocation. */
        float *vp;
        register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
        frame.vec[0] = 0.0f;
        f0 = func_001ACED8();
        f1 = 0.99f;
        __asm__("" : "+f"(f1)); /* DEBT(ORDER): Keep f1 live in a register at this instruction boundary. */
        ta1 = (u8 *)0x01B00000;
        __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
        f2 = 10.0f;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `f2 = 10.0f`. */
        ta1 += 0x7100;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `ta1 += 0x7100`. */
        f0 = f0 - f1;
        f3 = obj->f20;
        f1 = obj->f1C;
        m0 = &frame.u.m0;
        __asm__("" : "+r"(m0)); /* DEBT(ORDER): Keep m0 live in a register at this instruction boundary. */
        vp = frame.vec;
        __asm__("" : "+r"(vp)); /* DEBT(ORDER): Keep vp live in a register at this instruction boundary. */
        frame.u.m0.p[0] = ta1;
        f0 = f0 * f2;
        m0->p[1] = vp;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `m0->p[1] = vp`. */
        arg0 = m0;
        frame.vec[2] = 0.0f;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.vec[2] = 0.0f`. */
        f0 = f0 * f3;
        f1 = f1 + f0;
        frame.vec[1] = f1;
        func_01B10F30(arg0);

        obj->f20 *= 0.98f;
        break;
    }
    case 150:
        obj->state = 151;
    /* fallthrough */
    {
        CallMsg *m0_152;
        float *vec_152;
    case 151: {
        register u8 *ta0 __asm__("$4") = (u8 *)0x01B10000; /* DEBT(REG): Keep ta0 in $4 to reproduce the original argument-register allocation. */
        register float f2 __asm__("$f2"); /* DEBT(REG): Keep f2 in $f2 to reproduce the original temporary-register allocation. */
        int tv0;
        register float f3 __asm__("$f3"); /* DEBT(REG): Keep f3 in $f3 to reproduce the original temporary-register allocation. */
        register float f0 __asm__("$f0"); /* DEBT(REG): Keep f0 in $f0 to reproduce the original temporary-register allocation. */
        register int tv1 __asm__("$3"); /* DEBT(REG): Keep tv1 in $3 to reproduce the original temporary-register allocation. */
        register u8 *ta1 __asm__("$5"); /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
        register float f1 __asm__("$f1"); /* DEBT(REG): Keep f1 in $f1 to reproduce the original temporary-register allocation. */
        __asm__("" : "+r"(ta0)); /* DEBT(ORDER): Keep ta0 live in a register at this instruction boundary. */
        f2 = -20.0f;
        __asm__("" : "+f"(f2)); /* DEBT(ORDER): Keep f2 live in a register at this instruction boundary. */
        tv0 = 1;
        __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
        ta0 -= 0x6110;
        __asm__("" : "+r"(ta0)); /* DEBT(ORDER): Keep ta0 live in a register at this instruction boundary. */
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `ta0 -= 0x6110`. */
        *(s8 *)(ta0 + 0x14C) = tv0;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(s8 *)(ta0 + 0x14C) = tv0`. */
        m0_152 = &frame.u.m0;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `m0_152 = &frame.u.m0`. */
        f3 = 15.0f;
        vec_152 = frame.vec;
        f0 = -1.0f;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `f0 = -1.0f`. */
        tv1 = -0x800;
        p9030->f34 = f2;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9030->f34 = f2`. */
        ta1 = (u8 *)0x01B00000;
        __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
        p9030->f38 = 0.0f;
        ta1 += 0x7100;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `ta1 += 0x7100`. */
        f1 = -50.0f;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `f1 = -50.0f`. */
        ta0 = (u8 *)m0_152;
        __asm__("" : "+r"(ta0)); /* DEBT(ORDER): Keep ta0 live in a register at this instruction boundary. */
        p9230->f20 = f3;
        p9230->f24 = f0;
        p9230->f28 = 0.0f;
        p8fe0->f38 = f1;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p8fe0->f38 = f1`. */
        p9030->f30 = 0.0f;
        p8fe0->f30 = 0.0f;
        p8fe0->f34 = 0.0f;
        obj->f24 = 0.0f;
        frame.vec[0] = 0.0f;
        m0_152->p[1] = vec_152;
        f0 = obj->f24;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `f0 = obj->f24`. */
        p9590->w24 = tv1;
        frame.vec[1] = f0;
        p9590->w20 = 0;
        p9590->w28 = 0;
        frame.vec[2] = 0.0f;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.vec[2] = 0.0f`. */
        frame.u.m0.p[0] = ta1;
        func_01B10F30(ta0);

        obj->f3C = 0;
        obj->state++;
        goto case_152_body;
    }
    case 152:
        m0_152 = &frame.u.m0;
        vec_152 = frame.vec;
    case_152_body: {
        int tv1;
        register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
        register int tv0 __asm__("$2"); /* DEBT(REG): Keep tv0 in $2 to reproduce the original temporary-register allocation. */
        float f1;
        u8 *pv1;
        register float f0 __asm__("$f0"); /* DEBT(REG): Keep f0 in $f0 to reproduce the original temporary-register allocation. */
        register u8 *sp_reg __asm__("$29"); /* DEBT(REG): Keep sp_reg in $29 to reproduce the original temporary-register allocation. */
        tv1 = p9590->w20;
        arg0 = sp_reg + 112;
        tv0 = p9590->w24;
        tv1 -= 0x14;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `tv1 -= 0x14`. */
        f1 = p8fe0->f38;
        __asm__("" : "+f"(f1)); /* DEBT(ORDER): Keep f1 live in a register at this instruction boundary. */
        tv0 += 0x80;
        p9590->w20 = tv1;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9590->w20 = tv1`. */
        p9590->w24 = tv0;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9590->w24 = tv0`. */
        pv1 = (u8 *)0x01B00000;
        __asm__("" : "+r"(pv1)); /* DEBT(ORDER): Keep pv1 live in a register at this instruction boundary. */
        f0 = 0.3f;
        pv1 += 0x7100;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `pv1 += 0x7100`. */
        tv0 = obj->f3C;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `tv0 = obj->f3C`. */
        f1 = f1 - f0;
        frame.u.m0.p[0] = pv1;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[0] = pv1`. */
        tv0 -= 0x10;
        obj->f3C = tv0;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `obj->f3C = tv0`. */
        p8fe0->f38 = f1;
        frame.u.m0.w[1] = tv0;
        func_01B10EA0(arg0);

        {
            register u8 *ta1 __asm__("$5"); /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
            float f0b;
            void *arg0b;
            frame.vec[0] = 0.0f;
            ta1 = (u8 *)0x01B00000;
            __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
            m0_152->p[1] = vec_152;
        R1(vec_152); R1(vec_152); /* DEBT(FAKE): Artificial uses weight this pointer during register allocation. */
            ta1 += 0x7100;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `ta1 += 0x7100`. */
            f0b = obj->f24;
            arg0b = m0_152;
            frame.u.m0.p[0] = ta1;
            frame.vec[1] = f0b;
            frame.vec[2] = 0.0f;
            func_01B10F30(arg0b);
        }
        break;
    }
    }
    case 160:
        obj->state = 161;
    /* fallthrough */
    case 161:
        obj->state++;
        break;
    case 162:
        break;
    case 200: {
        int id;
        CallMsg *m0;
        {
            register float f1 __asm__("$f1") = -25.0f; /* DEBT(REG): Keep f1 in $f1 to reproduce the original temporary-register allocation. */
            register int tv0 __asm__("$2"); /* DEBT(REG): Keep tv0 in $2 to reproduce the original temporary-register allocation. */
            register float f2 __asm__("$f2"); /* DEBT(REG): Keep f2 in $f2 to reproduce the original temporary-register allocation. */
            float *tv1;
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            register float f3 __asm__("$f3"); /* DEBT(REG): Keep f3 in $f3 to reproduce the original temporary-register allocation. */
            register float f0 __asm__("$f0"); /* DEBT(REG): Keep f0 in $f0 to reproduce the original temporary-register allocation. */
            register float f4 __asm__("$f4"); /* DEBT(REG): Keep f4 in $f4 to reproduce the original temporary-register allocation. */
            u8 *pv0;
            register float f5 __asm__("$f5"); /* DEBT(REG): Keep f5 in $f5 to reproduce the original temporary-register allocation. */
            float f20;
            tv0 = 1000;
            f2 = -4.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `f2 = -4.0f`. */
            m0 = &frame.u.m0;
            p9030->f34 = f1;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9030->f34 = f1`. */
            tv1 = frame.vec;
            p9030->f38 = 0.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9030->f38 = 0.0f`. */
            arg0 = m0;
            __asm__("" : "+r"(arg0)); /* DEBT(ORDER): Keep arg0 live in a register at this instruction boundary. */
            f3 = 10.0f;
            f0 = -10.0f;
            p9230->f24 = f2;
            p9230->f28 = 0.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9230->f28 = 0.0f`. */
            p8fe0->f30 = f3;
            p8fe0->f34 = f0;
            p9590->w28 = 0;
            p9590->w20 = 0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9590->w20 = 0`. */
            p9590->w24 = 0;
            p9030->f30 = 0.0f;
            obj->f3C = tv0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `obj->f3C = tv0`. */
            f4 = 200.0f;
            __asm__("" : "+f"(f4)); /* DEBT(ORDER): Keep f4 live in a register at this instruction boundary. */
            pv0 = (u8 *)0x01B00000;
            __asm__("" : "+r"(pv0)); /* DEBT(ORDER): Keep pv0 live in a register at this instruction boundary. */
            f5 = 80.0f;
            __asm__("" : "+f"(f5)); /* DEBT(ORDER): Keep f5 live in a register at this instruction boundary. */
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `f5 = 80.0f`. */
            pv0 += 0x7100;
            p9230->f20 = 0.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9230->f20 = 0.0f`. */
            f20 = 100.0f;
            obj->f1C = f4;
            obj->f20 = f5;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `obj->f20 = f5`. */
            m0->p[1] = tv1;
            frame.vec[0] = 0.0f;
            frame.vec[1] = f20;
            frame.vec[2] = 0.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.vec[2] = 0.0f`. */
            frame.u.m0.p[0] = pv0;
            func_01B10F30(arg0);

            {
                int w = obj->f3C;
                register u8 *tv1b __asm__("$3"); /* DEBT(REG): Keep tv1b in $3 to reproduce the original temporary-register allocation. */
                register void *arg0b __asm__("$4"); /* DEBT(REG): Keep arg0b in $4 to reproduce the original argument-register allocation. */
                __asm__("" : "+r"(w)); /* DEBT(ORDER): Keep w live in a register at this instruction boundary. */
                tv1b = (u8 *)0x01B00000;
                __asm__("" : "+r"(tv1b)); /* DEBT(ORDER): Keep tv1b live in a register at this instruction boundary. */
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `tv1b = (u8 *)0x01B00000`. */
                tv1b += 0x7100;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `tv1b += 0x7100`. */
                arg0b = m0;
                __asm__("" : "+r"(arg0b)); /* DEBT(ORDER): Keep arg0b live in a register at this instruction boundary. */
                frame.u.m0.p[0] = tv1b;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[0] = tv1b`. */
                frame.u.m0.w[1] = w;
                func_01B10EA0(arg0b);
            }

            {
                register u8 *ta1 __asm__("$5") = (u8 *)0x01B00000; /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
                float f0b;
                register void *arg0b __asm__("$4"); /* DEBT(REG): Keep arg0b in $4 to reproduce the original argument-register allocation. */
                __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
                f0b = 786.0f;
                ta1 += 0x7100;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `ta1 += 0x7100`. */
                arg0b = m0;
                __asm__("" : "+r"(arg0b)); /* DEBT(ORDER): Keep arg0b live in a register at this instruction boundary. */
                frame.u.m0.p[0] = ta1;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[0] = ta1`. */
                m0->f[1] = f0b;
                frame.u.m0.w[2] = 0;
                frame.u.m0.w[3] = 0;
                func_01B11080(arg0b);
            }

            switch (func_001AF358()) {
            case 0x024F000A:
                p8fe0->f38 = 70.0f;
                obj->f28 = 0.15f;
                obj->f2C = 0.4f;
                break;
            case 0x024B0005:
                p8fe0->f38 = f20;
                obj->f28 = 0.15f;
                obj->f2C = 0.5f;
                break;
            default:
                p8fe0->f38 = f20;
                obj->f2C = 0.8f;
                obj->f28 = 0.0f;
                break;
            }
        }
        obj->f38 = 0;
        obj->state++;
        break;
    }
    case 201:
        p9030->f34 -= obj->f28;
        p9030->f38 -= obj->f2C;
        p8fe0->f38 -= obj->f2C;
        break;
    case 202:
        break;
    case 180:
        obj->state = 181;
    /* fallthrough */
    case 181:
        obj->f1C += 1.5f;
        obj->f20 -= 1.0f;
        frame.vec[0] = obj->f1C;
        frame.vec[1] = obj->f20;
        frame.vec[2] = 0.0f;
        obj->f3C -= 0x10;
        p9030->f34 -= obj->f28;
        p9030->f38 -= obj->f2C;
        p9230->f28 -= obj->f2C;
        break;
    case 410: {
        CallMsg *m0;
        {
            u8 *tv1 = (u8 *)0x01B10000;
            register u8 *tv0 __asm__("$2"); /* DEBT(REG): Keep tv0 in $2 to reproduce the original temporary-register allocation. */
            u8 *ta1;
            u8 *ta0;
            __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
            tv0 = (u8 *)0x01B00000;
            __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
            tv1 -= 0x6110;
            __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
            tv0 += 0xAB0;
            *(s8 *)(tv1 + 0x14C) = 0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(s8 *)(tv1 + 0x14C) = 0`. */
            ta1 = p70c0 + 0x20;
            __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
            p9030->p40 = tv0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9030->p40 = tv0`. */
            func_002DD0B0((u8 *)p8fe0 + 0x80, ta1);
            R50(p70c0); R50(p70c0); R50(p70c0); R50(p70c0); R50(p70c0); /* DEBT(FAKE): Artificial uses weight this pointer during register allocation. */
        }

        {
            register float f0 __asm__("$f0") = -40.0f; /* DEBT(REG): Keep f0 in $f0 to reproduce the original temporary-register allocation. */
            register float *ta1 __asm__("$5"); /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
            register float f1 __asm__("$f1"); /* DEBT(REG): Keep f1 in $f1 to reproduce the original temporary-register allocation. */
            register int tv0 __asm__("$2"); /* DEBT(REG): Keep tv0 in $2 to reproduce the original temporary-register allocation. */
            register int tv1 __asm__("$3"); /* DEBT(REG): Keep tv1 in $3 to reproduce the original temporary-register allocation. */
            u8 *pa1;
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `u8 *pa1`. */
            m0 = &frame.u.m0;
            __asm__("" : "+r"(m0)); /* DEBT(ORDER): Keep m0 live in a register at this instruction boundary. */
            ta1 = frame.vec;
            __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
            f1 = -14.0f;
            p8fe0->f38 = f0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p8fe0->f38 = f0`. */
            tv0 = -0x3000;
            m0->p[1] = ta1;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `m0->p[1] = ta1`. */
            tv1 = 0x1000;
            p9230->f24 = f1;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9230->f24 = f1`. */
            pa1 = (u8 *)0x01B00000;
            __asm__("" : "+r"(pa1)); /* DEBT(ORDER): Keep pa1 live in a register at this instruction boundary. */
            p9230->f28 = 0.0f;
            pa1 += 0x7100;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `pa1 += 0x7100`. */
            p9230->f20 = 0.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9230->f20 = 0.0f`. */
            arg0 = m0;
            p9590->w20 = tv0;
            p9590->w24 = tv1;
            p9590->w28 = 0;
            p8fe0->f30 = 0.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p8fe0->f30 = 0.0f`. */
            p8fe0->f34 = 0.0f;
            frame.vec[0] = 0.0f;
            frame.vec[1] = 0.0f;
            frame.vec[2] = 0.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.vec[2] = 0.0f`. */
            frame.u.m0.p[0] = pa1;
            func_01B10F30(arg0);
        }

        frame.u.m0.p[0] = D_01B07100_b;
        m0->f[1] = 786.0f;
        frame.u.m0.w[2] = 0;
        frame.u.m0.w[3] = 0;
        func_01B11080(m0);

        {
            register u8 *tv1 __asm__("$3") = (u8 *)0x01B00000; /* DEBT(REG): Keep tv1 in $3 to reproduce the original temporary-register allocation. */
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `func_01B11080(m0)`. */
            arg0 = m0;
            __asm__("" : "+r"(arg0)); /* DEBT(ORDER): Keep arg0 live in a register at this instruction boundary. */
            tv1 += 0x7100;
            frame.u.m0.p[1] = NULL;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[1] = NULL`. */
            frame.u.m0.p[0] = tv1;
            func_01B10EA0(arg0);
        }

        obj->state++;
        break;
    }
    case 411:
        obj->f38 = 0;
        obj->state = 412;
    /* fallthrough */
    case 412:
        p8fe0->f38 -= 1.0f;
        if (obj->f38 >= 40) {
            obj->state++;
        }
        break;
    case 413:
        break;
    case 400: {
        int id;
        CallMsg *m0;
        {
            register int tv0 __asm__("$2") = -0x3000; /* DEBT(REG): Keep tv0 in $2 to reproduce the original temporary-register allocation. */
            int tv1;
            tv1 = 0x1000;
            p9590->w20 = tv0;
            p9590->w24 = tv1;
            p9590->w28 = 0;
            id = func_001AF358();
        }
        if (id == 0x024B0005 || id == 0x024F000A) {
            float f1 = -40.0f;
            float f0;
            register u8 *ta1 __asm__("$5"); /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            register float f2 __asm__("$f2"); /* DEBT(REG): Keep f2 in $f2 to reproduce the original temporary-register allocation. */
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `float f0`. */
            m0 = &frame.u.m0;
            __asm__("" : "+r"(m0)); /* DEBT(ORDER): Keep m0 live in a register at this instruction boundary. */
            f0 = -14.0f;
            __asm__("" : "+f"(f0)); /* DEBT(ORDER): Keep f0 live in a register at this instruction boundary. */
            ta1 = (u8 *)0x01B00000;
            __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
            p8fe0->f38 = f1;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p8fe0->f38 = f1`. */
            ta1 += 0x7100;
            p9230->f24 = f0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9230->f24 = f0`. */
            arg0 = m0;
            p9230->f28 = 0.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9230->f28 = 0.0f`. */
            p9230->f20 = 0.0f;
            f2 = 400.0f;
            p8fe0->f30 = 0.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p8fe0->f30 = 0.0f`. */
            p8fe0->f34 = 0.0f;
            m0->f[1] = f2;
            frame.u.m0.p[0] = ta1;
            frame.u.m0.w[2] = 0;
            frame.u.m0.w[3] = 0;
            func_01B11080(arg0);
        } else {
            float f1;
            float f0;
            register u8 *tv0 __asm__("$2"); /* DEBT(REG): Keep tv0 in $2 to reproduce the original temporary-register allocation. */
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            register float f2 __asm__("$f2"); /* DEBT(REG): Keep f2 in $f2 to reproduce the original temporary-register allocation. */
            m0 = &frame.u.m0;
            __asm__("" : "+r"(m0)); /* DEBT(ORDER): Keep m0 live in a register at this instruction boundary. */
            f1 = -80.0f;
            f0 = -14.0f;
            __asm__("" : "+f"(f0)); /* DEBT(ORDER): Keep f0 live in a register at this instruction boundary. */
            tv0 = (u8 *)0x01B00000;
            __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
            p8fe0->f38 = f1;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p8fe0->f38 = f1`. */
            tv0 += 0x7100;
            p9230->f24 = f0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9230->f24 = f0`. */
            arg0 = m0;
            p9230->f28 = 0.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9230->f28 = 0.0f`. */
            p9230->f20 = 0.0f;
            f2 = 786.0f;
            p8fe0->f30 = 0.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p8fe0->f30 = 0.0f`. */
            p8fe0->f34 = 0.0f;
            m0->f[1] = f2;
            frame.u.m0.p[0] = tv0;
            frame.u.m0.w[2] = 0;
            frame.u.m0.w[3] = 0;
            func_01B11080(arg0);
        }
        {
            float *tv0 = frame.vec;
            register u8 *tv1 __asm__("$3"); /* DEBT(REG): Keep tv1 in $3 to reproduce the original temporary-register allocation. */
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            frame.vec[0] = 0.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.vec[0] = 0.0f`. */
            tv1 = (u8 *)0x01B00000;
            __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
            m0->p[1] = tv0;
            tv1 += 0x7100;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `tv1 += 0x7100`. */
            arg0 = m0;
            frame.vec[1] = 0.0f;
            frame.vec[2] = 0.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.vec[2] = 0.0f`. */
            frame.u.m0.p[0] = tv1;
            func_01B10F30(arg0);
        }

        {
            register u8 *ta0 __asm__("$4") = (u8 *)0x01B00000; /* DEBT(REG): Keep ta0 in $4 to reproduce the original argument-register allocation. */
            __asm__("" : "+r"(ta0)); /* DEBT(ORDER): Keep ta0 live in a register at this instruction boundary. */
            frame.u.m0.p[1] = NULL;
            ta0 += 0x7100;
            frame.u.m0.p[0] = ta0;
            func_01B10EA0(m0);
        }

        {
            register u8 *ta1 __asm__("$5") = (u8 *)0x01B00000; /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
            arg0 = m0;
            __asm__("" : "+r"(arg0)); /* DEBT(ORDER): Keep arg0 live in a register at this instruction boundary. */
            ta1 += 0x7100;
            frame.u.m0.p[1] = p70c0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[1] = p70c0`. */
            frame.u.m0.p[0] = ta1;
            func_01B10C40(arg0);
        }

        obj->state++;
        break;
    }
    case 401: {
        register u8 *tv1 __asm__("$3") = (u8 *)0x01B00000; /* DEBT(REG): Keep tv1 in $3 to reproduce the original temporary-register allocation. */
        float f0;
        CallMsg *m0;
        register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
        __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
        f0 = 0.9f;
        tv1 += 0x7100;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `tv1 += 0x7100`. */
        m0 = &frame.u.m0;
        frame.u.m0.p[0] = tv1;
        arg0 = m0;
        __asm__("" : "+r"(arg0)); /* DEBT(ORDER): Keep arg0 live in a register at this instruction boundary. */
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `arg0 = m0`. */
        m0->f[1] = f0;
        func_01B10CF8(arg0);

        obj->state++;
    }
    /* fallthrough */
    case 402:
        ((Obj70C0 *)p70c0)->f34 += 13.0f;
        if (((Obj70C0 *)p70c0)->w38 & 1) {
            register u8 *ta0 __asm__("$4"); /* DEBT(REG): Keep ta0 in $4 to reproduce the original argument-register allocation. */
            p9030->p40 = D_01B00AB0;
            func_002DD0B0(&p9030->f30, p70c0 + 0x20);

            ta0 = D_01B07100_e;
            frame.u.m0.p[1] = p9030;
            frame.u.m0.p[0] = ta0;
            func_01B10C40(&frame.u.m0);

            obj->state++;
        }
        break;
    case 403:
        break;
    case 700: {
        u8 *dst;
        CallMsg *m0;
        float f20;
        {
            register u8 *ta1 __asm__("$5") = (u8 *)0x01B00000; /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
            CallMsg *m_first;
            __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
            m_first = &frame.u.m0;
            __asm__ volatile("" : "+r"(m_first)); /* DEBT(ORDER): Keep m_first live in a register at this instruction boundary. */
            ta1 += 0x7100;
            frame.u.m0.p[1] = NULL;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[1] = NULL`. */
            frame.u.m0.p[0] = ta1;
            func_01B10CF8(m_first);
        }

        dst = (u8 *)p8fe0 + 0x80;
        {
            register u8 *tv0 __asm__("$2"); /* DEBT(REG): Keep tv0 in $2 to reproduce the original temporary-register allocation. */
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `dst = (u8 *)p8fe0 + 0x80`. */
            f20 = 50.0f;
            __asm__("" : "+f"(f20)); /* DEBT(ORDER): Keep f20 live in a register at this instruction boundary. */
            tv0 = (u8 *)0x01B10000;
            __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `tv0 = (u8 *)0x01B10000`. */
            arg0 = dst;
            __asm__("" : "+r"(arg0)); /* DEBT(ORDER): Keep arg0 live in a register at this instruction boundary. */
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `arg0 = dst`. */
            tv0 -= 0x7400;
            __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
            func_002DD0B0(arg0, tv0 + 0x20);
        }

        {
            float *tv0;
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            m0 = &frame.u.m0;
            __asm__("" : "+r"(m0)); /* DEBT(ORDER): Keep m0 live in a register at this instruction boundary. */
            tv0 = frame.vec;
            frame.u.m0.p[0] = p8ea0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[0] = p8ea0`. */
            arg0 = m0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `arg0 = m0`. */
            m0->p[1] = tv0;
            func_01B13BB0(arg0);
        }

        {
            float f0 = frame.vec[1];
            register u8 *tv1 __asm__("$3"); /* DEBT(REG): Keep tv1 in $3 to reproduce the original temporary-register allocation. */
            float f1;
            register u8 *ta1 __asm__("$5"); /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            __asm__("" : "+f"(f0)); /* DEBT(ORDER): Keep f0 live in a register at this instruction boundary. */
            tv1 = (u8 *)0x01B10000;
            __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
            f1 = 20.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `f1 = 20.0f`. */
            tv1 -= 0x6110;
            __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
            ta1 = tv1 - 0xB0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `ta1 = tv1 - 0xB0`. */
            arg0 = frame.mtx;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `arg0 = frame.mtx`. */
            f0 = f0 - f1;
            p9030->f34 = f0;
            func_002DCF48(arg0, ta1);
        }
        func_002DCE08(&p9230->f20, frame.mtx, dst);

        {
            register u8 *ta0 __asm__("$4") = (u8 *)0x01B10000; /* DEBT(REG): Keep ta0 in $4 to reproduce the original argument-register allocation. */
            float f0;
            __asm__("" : "+r"(ta0)); /* DEBT(ORDER): Keep ta0 live in a register at this instruction boundary. */
            f0 = -400.0f;
            __asm__("" : "+f"(f0)); /* DEBT(ORDER): Keep f0 live in a register at this instruction boundary. */
            ta0 -= 0x6260;
            p9590->w28 = 0;
            p8fe0->p40 = ta0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p8fe0->p40 = ta0`. */
            p9030->f38 = f0;
            p9030->p40 = ta0;
            p9030->f30 = f20;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9030->f30 = f20`. */
            p9030->f34 = 0.0f;
            p9590->w20 = 0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p9590->w20 = 0`. */
            p9590->w24 = 0;
        }

        switch (func_001AF358()) {
        case 0x02370000:
            p8fe0->f30 = -20.0f;
            p8fe0->f34 = -100.0f;
            p8fe0->f38 = 200.0f;
            break;
        case 0x02380000:
            p8fe0->f30 = -200.0f;
            p8fe0->f34 = -100.0f;
            p8fe0->f38 = 200.0f;
            break;
        case 0x024F000A:
            p8fe0->f30 = -20.0f;
            p8fe0->f34 = -50.0f;
            p8fe0->f38 = f20;
            break;
        default:
            p8fe0->f30 = -20.0f;
            p8fe0->f34 = -50.0f;
            p8fe0->f38 = 100.0f;
            break;
        }
        if (func_001AF358() == 0x02380000) {
            register u8 *ta1 __asm__("$5") = (u8 *)0x01B00000; /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
            int tv0;
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
            tv0 = 0x800;
            ta1 += 0x7100;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `ta1 += 0x7100`. */
            arg0 = m0;
            __asm__("" : "+r"(arg0)); /* DEBT(ORDER): Keep arg0 live in a register at this instruction boundary. */
            frame.u.m0.p[0] = ta1;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[0] = ta1`. */
            m0->w[1] = tv0;
            func_01B10EA0(arg0);
        } else {
            u8 *tv1 = (u8 *)0x01B00000;
            register int tv0 __asm__("$2"); /* DEBT(REG): Keep tv0 in $2 to reproduce the original temporary-register allocation. */
            void *arg0;
            __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
            tv0 = 0x200;
            __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
            tv1 += 0x7100;
            arg0 = m0;
            __asm__("" : "+r"(arg0)); /* DEBT(ORDER): Keep arg0 live in a register at this instruction boundary. */
            frame.u.m0.p[0] = tv1;
            m0->w[1] = tv0;
            func_01B10EA0(arg0);
        }
        obj->state++;
        break;
    }
    case 701:
        break;
    case 10000:
        m2 = p8cc0;
        func_01B125C0(&m2);
        m3 = p8cc0;
        func_01B11FF0(&m3);
        {
            register u8 *ta0 __asm__("$4") = D_01B07100; /* DEBT(REG): Keep ta0 in $4 to reproduce the original argument-register allocation. */
            m4 = ta0;
            func_01B11820(&m4);
        }
        {
            register u8 *ta1 __asm__("$5") = D_01B07100_b; /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
            m5 = ta1;
            func_01B11220(&m5);
        }
        m6 = update->node;
        func_01B1CFE0(&m6);
        break;
    }

    obj->f38++;
    obj->f34++;
}
