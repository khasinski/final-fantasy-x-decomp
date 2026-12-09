#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1C[0x18];
    int f34;
    int f38;
} ObjAA28;

typedef struct {
    void *f00;
    ObjAA28 *obj;
} MsgAA28;

typedef union {
    void *p[6];
    int w[6];
    float f[6];
    u8 b[24];
} CallMsg;

typedef struct {
    u8 pad00[0x114];
    int id;
    u8 pad118[0x290 - 0x118];
} Entry5450;

typedef struct {
    Entry5450 entries[9];
    u8 pad[0x1720 - 9 * 0x290];
    int count;
} Table5450;

extern int D_01B00908;
extern u8 D_01B00A60[];
extern u8 D_01B00AC0[];
extern u8 D_01B00D00[];
extern u8 D_01B00D20[];
extern u8 D_01B00D60[];
extern u8 D_01B052D0[];
extern u8 D_01B05310[];
extern u8 D_01B05450[];
extern u8 D_01B06BF0[];
extern u8 D_01B06D50[];
extern u8 D_01B06E10[];
extern u8 D_01B070B0[];
extern u8 D_01B071A0[];
extern u8 D_01B071F0[];
extern u8 D_01B07350[];
extern u8 D_01B07440[];
extern u8 D_01B07770[];
extern u8 D_01B077A0[];
extern u8 D_01B07FB0[];
extern u8 D_01B08100[];
extern u8 D_01B09BE8[];

extern u8 D_01B07350_b[];
extern u8 D_01B07350_c[];
extern u8 D_01B07770_b[];
extern u8 D_01B07770_c[];
extern u8 D_01B07FB0_b[];
extern u8 D_01B07FB0_c[];
extern u8 D_01B07FB0_d[];
extern u8 D_01B08100_b[];
extern u8 D_01B08100_c[];
extern u8 D_01B077A0_b[];
extern u8 D_01B077A0_c[];
extern u8 D_01B05450_b[];
extern u8 D_01B071A0_b[];
extern float D_01B1B3F8;

extern int func_001AF358(void);
extern int func_001B4E18(int);
extern void func_001B5810(int, int);
extern u8 *func_001E4F58(int, int *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCF48(void *, void *);
extern void func_002DD0B0(void *, void *);

extern void func_01B0A6C0(void *, void *);
extern void func_01B0CF90(void *);
extern void func_01B0D438(void *);
extern void func_01B0DCF8(void *);
extern void func_01B0DD18(void *);
extern void func_01B0DD98(void *);
extern void func_01B0DDB0(void *);
extern void func_01B0DF58(void *);
extern void func_01B0DFE8(void *);
extern void func_01B0E138(void *);
extern void func_01B0E1C8(void *);
extern void func_01B0E2D8(void *);
extern void func_01B0E8D8(void *);
extern void func_01B10C68(void *);
extern void func_01B10D80(void *);
extern void func_01B10DF0(void *);
extern void func_01B13B90(void *);
extern void func_01B13CC0(void *);
extern void func_01B14848(void *);
extern void func_01B14D18(void *);
extern void func_01B153B0(void *);
extern void func_01B16068(void *);
extern void func_01B1A098(void *);

void func_01B0AA28(MsgAA28 *a0)
{
    struct {
        float mtx[16];
        float vec[4];
        u8 pad50[0x20];
        union {
            CallMsg m0;
            struct {
                u8 pad[0x10];
                CallMsg m1;
            } s;
            u8 pad_all[0x30];
        } u;
        int count;
        void *m2;
        void *m3;
        void *m4;
    } frame;
    u8 *p71f0 = D_01B071F0;
    u8 *r3 = D_01B070B0;
    u8 *p7440 = D_01B07440;
    u8 *r1 = D_01B06D50;
    u8 *p5310 = D_01B05310;
    u8 *r2 = D_01B052D0;
    Table5450 *p5450 = (Table5450 *)D_01B05450;
    ObjAA28 *obj = a0->obj;
    u8 *p7240 = p71f0 + 0x50;

    switch (obj->state) {
    case 0:
        obj->state = 1;
        break;
    case 1:
        break;
    case 410: {
        u8 *p;
        int i;
        int j;
        int n;

        {
            CallMsg *m;
            float f20;
            float f21;
            u8 *c_r2;
            {
                u8 *v1 = (u8 *)0x01B00000;
                register int w __asm__("$2"); /* DEBT(REG): Keep w in $2 to reproduce the original temporary-register allocation. */
                register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
                __asm__("" : "+r"(v1)); /* DEBT(ORDER): Keep v1 live in a register at this instruction boundary. */
                c_r2 = (u8 *)0x01B00000;
                __asm__("" : "+r"(c_r2)); /* DEBT(ORDER): Keep c_r2 live in a register at this instruction boundary. */
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `c_r2 = (u8 *)0x01B00000`. */
                m = &frame.u.m0;
                __asm__("" : "+r"(m)); /* DEBT(ORDER): Keep m live in a register at this instruction boundary. */
                c_r2 = c_r2 + 0xD20;
                __asm__("" : "+r"(c_r2)); /* DEBT(ORDER): Keep c_r2 live in a register at this instruction boundary. */
                w = *(int *)(v1 + 0x908);
                arg0 = m;
                m->p[1] = c_r2;
                frame.u.m0.p[0] = r3;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[0] = r3`. */
                frame.u.m0.w[2] = w;
                frame.u.m0.b[12] = 0;
                func_01B10DF0(arg0);
            }

            {
                u8 *ta0;
                register u8 *ta1 __asm__("$5"); /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `u8 *ta0`. */
                f20 = 1.0f;
                __asm__("" : "+f"(f20)); /* DEBT(ORDER): Keep f20 live in a register at this instruction boundary. */
                ta0 = (u8 *)0x01B10000;
                __asm__("" : "+r"(ta0)); /* DEBT(ORDER): Keep ta0 live in a register at this instruction boundary. */
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `ta0 = (u8 *)0x01B10000`. */
                ta1 = r3;
                __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
                f21 = -40.0f;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `f21 = -40.0f`. */
                func_01B0A6C0(ta0 - 0x6418, ta1);
            }

            {
                register u8 *t __asm__("$4") = D_01B07350; /* DEBT(REG): Keep t in $4 to reproduce the original argument-register allocation. */
                register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
                frame.u.m0.p[0] = t;
                arg0 = m;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `arg0 = m`. */
                m->p[1] = c_r2;
                func_01B14848(arg0);
            }

            {
                u8 *v0 = p7440 - 0xD0;
                register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
                frame.u.m0.p[0] = r3;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[0] = r3`. */
                arg0 = m;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `arg0 = m`. */
                frame.u.m0.p[1] = v0;
                func_01B10C68(arg0);
            }

            {
                register u8 *t1 __asm__("$5") = (u8 *)0x01B00000; /* DEBT(REG): Keep t1 in $5 to reproduce the original argument-register allocation. */
                register u8 *t2 __asm__("$6"); /* DEBT(REG): Keep t2 in $6 to reproduce the original argument-register allocation. */
                void *arg0;
                __asm__("" : "+r"(t1)); /* DEBT(ORDER): Keep t1 live in a register at this instruction boundary. */
                t2 = (u8 *)0x01B00000;
                __asm__("" : "+r"(t2)); /* DEBT(ORDER): Keep t2 live in a register at this instruction boundary. */
                t1 += 0x7350;
                __asm__("" : "+r"(t1)); /* DEBT(ORDER): Keep t1 live in a register at this instruction boundary. */
                t2 += 0x7770;
                __asm__("" : "+r"(t2)); /* DEBT(ORDER): Keep t2 live in a register at this instruction boundary. */
                *(float *)(t1 + 0x2C) = f20;
                arg0 = m;
                frame.u.m0.p[0] = t2;
                m->p[1] = c_r2;
                func_01B153B0(arg0);
            }

            {
                register u8 *t __asm__("$3") = (u8 *)0x01B00000; /* DEBT(REG): Keep t in $3 to reproduce the original temporary-register allocation. */
                register u8 *v0 __asm__("$2"); /* DEBT(REG): Keep v0 in $2 to reproduce the original temporary-register allocation. */
                register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
                __asm__("" : "+r"(t)); /* DEBT(ORDER): Keep t live in a register at this instruction boundary. */
                frame.u.m0.p[0] = r3;
                t += 0x7770;
                __asm__("" : "+r"(t)); /* DEBT(ORDER): Keep t live in a register at this instruction boundary. */
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `t += 0x7770`. */
                arg0 = m;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `arg0 = m`. */
                v0 = t + 0x20;
                frame.u.m0.p[1] = v0;
                func_01B10D80(arg0);
            }

            {
                u8 *c_r3;
                {
                    register u8 *ta0 __asm__("$4") = (u8 *)0x01B00000; /* DEBT(REG): Keep ta0 in $4 to reproduce the original argument-register allocation. */
                register u8 *ta1 __asm__("$5"); /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
                register u8 *tv1 __asm__("$3"); /* DEBT(REG): Keep tv1 in $3 to reproduce the original temporary-register allocation. */
                CallMsg *m1;
                register u8 *ta2 __asm__("$6"); /* DEBT(REG): Keep ta2 in $6 to reproduce the original argument-register allocation. */
                __asm__("" : "+r"(ta0)); /* DEBT(ORDER): Keep ta0 live in a register at this instruction boundary. */
                ta1 = (u8 *)0x01B00000;
                __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
                ta0 += 0x7350;
                ta1 += 0x7FB0;
                __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
                tv1 = (u8 *)0x01B00000;
                __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
                frame.u.s.m1.p[3] = ta0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.s.m1.p[3] = ta0`. */
                m1 = &frame.u.s.m1;
                frame.u.s.m1.p[0] = ta1;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.s.m1.p[0] = ta1`. */
                tv1 += 0xAC0;
                ta2 = (u8 *)0x01B00000;
                __asm__("" : "+r"(ta2)); /* DEBT(ORDER): Keep ta2 live in a register at this instruction boundary. */
                m1->p[2] = tv1;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `m1->p[2] = tv1`. */
                ta2 += 0x7770;
                c_r3 = (u8 *)0x01B00000;
                __asm__("" : "+r"(c_r3)); /* DEBT(ORDER): Keep c_r3 live in a register at this instruction boundary. */
                frame.u.s.m1.p[4] = ta2;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.s.m1.p[4] = ta2`. */
                c_r3 += 0xA60;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `c_r3 += 0xA60`. */
                ta0 = (u8 *)m1;
                __asm__("" : "+r"(ta0)); /* DEBT(ORDER): Keep ta0 live in a register at this instruction boundary. */
                m1->p[1] = c_r2;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `m1->p[1] = c_r2`. */
                m1->p[5] = c_r3;
                func_01B16068(ta0);
            }

            frame.u.m0.p[0] = r1;
            m->p[1] = D_01B00D60;
            func_01B13B90(m);

            {
                float fhalf = 0.5f;
                register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
                arg0 = m;
                frame.u.m0.p[0] = r1;
                *(float *)(r1 + 0x30) = fhalf;
                *(float *)(r1 + 0x6C) = fhalf;
                *(float *)(r1 + 0x68) = fhalf;
                *(float *)(r1 + 0x64) = fhalf;
                *(float *)(r1 + 0x60) = fhalf;
                *(float *)(r1 + 0x38) = fhalf;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(r1 + 0x38) = fhalf`. */
                *(float *)(r1 + 0x34) = fhalf;
                frame.u.m0.p[1] = 0;
                m->f[2] = f20;
                func_01B13CC0(arg0);
            }

            {
                u8 *c_r1;
                {
                    register u8 *ta0 __asm__("$4") = (u8 *)0x01B00000; /* DEBT(REG): Keep ta0 in $4 to reproduce the original argument-register allocation. */
                u8 *tv1;
                register int w __asm__("$2"); /* DEBT(REG): Keep w in $2 to reproduce the original temporary-register allocation. */
                __asm__("" : "+r"(ta0)); /* DEBT(ORDER): Keep ta0 live in a register at this instruction boundary. */
                tv1 = (u8 *)0x01B00000;
                __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
                ta0 += 0x5450;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `ta0 += 0x5450`. */
                c_r1 = (u8 *)0x01B00000;
                __asm__("" : "+r"(c_r1)); /* DEBT(ORDER): Keep c_r1 live in a register at this instruction boundary. */
                w = *(int *)(tv1 + 0x908);
                __asm__("" : "+r"(w)); /* DEBT(ORDER): Keep w live in a register at this instruction boundary. */
                c_r1 += 0xD00;
                frame.u.m0.p[0] = ta0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[0] = ta0`. */
                m->p[1] = c_r1;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `m->p[1] = c_r1`. */
                ta0 = (u8 *)m;
                frame.u.m0.w[2] = w;
                frame.u.m0.w[3] = 0;
                frame.u.m0.b[16] = 0;
                func_01B0D438(ta0);
            }

            {
                register u8 *t1 __asm__("$5") = (u8 *)0x01B00000; /* DEBT(REG): Keep t1 in $5 to reproduce the original argument-register allocation. */
                register u8 *t2 __asm__("$6"); /* DEBT(REG): Keep t2 in $6 to reproduce the original argument-register allocation. */
                __asm__("" : "+r"(t1)); /* DEBT(ORDER): Keep t1 live in a register at this instruction boundary. */
                t2 = (u8 *)0x01B00000;
                __asm__("" : "+r"(t2)); /* DEBT(ORDER): Keep t2 live in a register at this instruction boundary. */
                t1 += 0x6E10;
                __asm__("" : "+r"(t1)); /* DEBT(ORDER): Keep t1 live in a register at this instruction boundary. */
                t2 += 0x5450;
                __asm__("" : "+r"(t2)); /* DEBT(ORDER): Keep t2 live in a register at this instruction boundary. */
                frame.u.m0.p[0] = t1;
                m->p[1] = c_r2;
                frame.u.m0.p[2] = t2;
                func_01B0CF90(m);
            }

            {
                u8 *tv0 = (u8 *)0x01B00000;
                u8 *tv1;
                register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
                __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
                tv1 = (u8 *)0x01B00000;
                __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
                m->p[1] = c_r1;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `m->p[1] = c_r1`. */
                tv0 += 0x6BF0;
                __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
                tv1 += 0x71A0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `tv1 += 0x71A0`. */
                arg0 = m;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `arg0 = m`. */
                frame.u.m0.p[2] = tv0;
                frame.u.m0.p[0] = tv1;
                func_01B14D18(arg0);
            }
            }

            {
                register float f1 __asm__("$f1") = -0.55f; /* DEBT(REG): Keep f1 in $f1 to reproduce the original temporary-register allocation. */
                register u8 *ta1 __asm__("$5"); /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
                float f2;
                register float f0 __asm__("$f0"); /* DEBT(REG): Keep f0 in $f0 to reproduce the original temporary-register allocation. */
                register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
                __asm__("" : "+f"(f1)); /* DEBT(ORDER): Keep f1 live in a register at this instruction boundary. */
                ta1 = (u8 *)0x01B00000;
                __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
                f2 = 15.0f;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `f2 = 15.0f`. */
                ta1 += 0x71A0;
                __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
                f0 = -0.1f;
                __asm__("" : "+f"(f0)); /* DEBT(ORDER): Keep f0 live in a register at this instruction boundary. */
                arg0 = m;
                *(float *)(ta1 + 0x30) = f1;
                *(float *)(ta1 + 0x38) = f0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(ta1 + 0x38) = f0`. */
                *(float *)(ta1 + 0x34) = f2;
                frame.u.m0.p[0] = p7440;
                m->p[1] = c_r2;
                func_01B14848(arg0);
            }

            {
                u8 *v0 = (u8 *)0x01B20000;
                register float f1 __asm__("$f1"); /* DEBT(REG): Keep f1 in $f1 to reproduce the original temporary-register allocation. */
                register float f2 __asm__("$f2"); /* DEBT(REG): Keep f2 in $f2 to reproduce the original temporary-register allocation. */
                register u8 *ta2 __asm__("$6"); /* DEBT(REG): Keep ta2 in $6 to reproduce the original argument-register allocation. */
                register float f0 __asm__("$f0"); /* DEBT(REG): Keep f0 in $f0 to reproduce the original temporary-register allocation. */
                register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
                __asm__("" : "+r"(v0)); /* DEBT(ORDER): Keep v0 live in a register at this instruction boundary. */
                f1 = -10.0f;
                f2 = *(float *)(v0 - 0x4C08);
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `f2 = *(float *)(v0 - 0x4C08)`. */
                ta2 = (u8 *)0x01B00000;
                __asm__("" : "+r"(ta2)); /* DEBT(ORDER): Keep ta2 live in a register at this instruction boundary. */
                f0 = -18.0f;
                __asm__("" : "+f"(f0)); /* DEBT(ORDER): Keep f0 live in a register at this instruction boundary. */
                ta2 += 0x77A0;
                *(float *)(p7440 + 0x20) = f1;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(p7440 + 0x20) = f1`. */
                arg0 = m;
                *(float *)(p7440 + 0x24) = f0;
                *(float *)(p7440 + 0x28) = f2;
                *(float *)(p7440 + 0x2C) = f20;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(p7440 + 0x2C) = f20`. */
                frame.u.m0.p[0] = ta2;
                m->p[1] = c_r2;
                func_01B153B0(arg0);
            }

            {
                register u8 *tv1 __asm__("$3") = (u8 *)0x01B00000; /* DEBT(REG): Keep tv1 in $3 to reproduce the original temporary-register allocation. */
                int tv0;
                register u8 *ta1 __asm__("$5"); /* DEBT(REG): Keep ta1 in $5 to reproduce the original argument-register allocation. */
                register u8 *ta2 __asm__("$6"); /* DEBT(REG): Keep ta2 in $6 to reproduce the original argument-register allocation. */
                void *arg0;
                __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
                frame.u.m0.p[3] = p7440;
                tv1 += 0x77A0;
                __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `tv1 += 0x77A0`. */
                tv0 = -0x2000;
                __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
                ta1 = (u8 *)0x01B10000;
                __asm__("" : "+r"(ta1)); /* DEBT(ORDER): Keep ta1 live in a register at this instruction boundary. */
                m->p[5] = c_r3;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `m->p[5] = c_r3`. */
                *(int *)(tv1 + 0x24) = tv0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(int *)(tv1 + 0x24) = tv0`. */
                ta1 -= 0x7F00;
                *(int *)(tv1 + 0x20) = 0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(int *)(tv1 + 0x20) = 0`. */
                ta2 = (u8 *)0x01B00000;
                __asm__("" : "+r"(ta2)); /* DEBT(ORDER): Keep ta2 live in a register at this instruction boundary. */
                *(int *)(tv1 + 0x28) = 0;
                ta2 += 0x7FB0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `ta2 += 0x7FB0`. */
                frame.u.m0.p[0] = ta1;
                arg0 = m;
                m->p[1] = c_r2;
                frame.u.m0.p[2] = ta2;
                frame.u.m0.p[4] = tv1;
                func_01B16068(arg0);
            }
            }

            {
                u8 *tv0;
                register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
                frame.u.m0.p[0] = p7240;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `frame.u.m0.p[0] = p7240`. */
                tv0 = (u8 *)0x01B00000;
                __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
                m->p[1] = c_r2;
                tv0 += 0x7FB0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `tv0 += 0x7FB0`. */
                arg0 = m;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `arg0 = m`. */
                frame.u.m0.p[2] = tv0;
                func_01B14D18(arg0);
            }

            {
                float f2 = *(float *)(p7440 + 0x20);
                register u8 *tv1 __asm__("$3"); /* DEBT(REG): Keep tv1 in $3 to reproduce the original temporary-register allocation. */
                register float f0 __asm__("$f0"); /* DEBT(REG): Keep f0 in $f0 to reproduce the original temporary-register allocation. */
                register float f1 __asm__("$f1"); /* DEBT(REG): Keep f1 in $f1 to reproduce the original temporary-register allocation. */
                void *arg0;
                __asm__("" : "+f"(f2)); /* DEBT(ORDER): Keep f2 live in a register at this instruction boundary. */
                tv1 = (u8 *)0x01B10000;
                __asm__("" : "+r"(tv1)); /* DEBT(ORDER): Keep tv1 live in a register at this instruction boundary. */
                f0 = *(float *)(p7440 + 0x24);
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `f0 = *(float *)(p7440 + 0x24)`. */
                tv1 -= 0x7F00;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `tv1 -= 0x7F00`. */
                f1 = *(float *)(p7440 + 0x28);
                arg0 = m;
                *(float *)(p7240 + 0x30) = f2;
                *(float *)(p7240 + 0x34) = f0;
                *(float *)(p7240 + 0x38) = f1;
                frame.u.m0.p[0] = p71f0;
                m->p[1] = c_r2;
                frame.u.m0.p[2] = tv1;
                func_01B14D18(arg0);
            }

            {
                float f786 = 786.0f;
                void *arg0;
                arg0 = m;
                m->p[1] = c_r2;
                m->f[2] = f786;
                *(float *)(p71f0 + 0x30) = 0.0f;
                *(float *)(p71f0 + 0x34) = 0.0f;
                *(float *)(p71f0 + 0x38) = f21;
                frame.u.m0.p[0] = p5310;
                func_01B0E1C8(arg0);
            }

            {
                register void *arg0 __asm__("$4") = m; /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
                frame.u.m0.p[0] = p5310;
                frame.u.m0.p[1] = 0;
                func_01B0DD98(arg0);
            }

            {
                register void *arg0 __asm__("$4") = m; /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `func_01B0DD98(arg0)`. */
                frame.u.m0.p[0] = p5310;
                frame.u.m0.p[1] = p7240;
                func_01B0DCF8(arg0);
            }

            {
                register void *arg0 __asm__("$4") = m; /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `func_01B0DCF8(arg0)`. */
                frame.u.m0.p[0] = p5310;
                frame.u.m0.p[1] = p71f0;
                func_01B0DD18(arg0);
            }

            {
                float f0 = 11.155029296875f;
                register u8 *ta2 __asm__("$6"); /* DEBT(REG): Keep ta2 in $6 to reproduce the original argument-register allocation. */
                register float f3 __asm__("$f3"); /* DEBT(REG): Keep f3 in $f3 to reproduce the original temporary-register allocation. */
                int tv1;
                int tv0;
                register float f1 __asm__("$f1"); /* DEBT(REG): Keep f1 in $f1 to reproduce the original temporary-register allocation. */
                register float f2 __asm__("$f2"); /* DEBT(REG): Keep f2 in $f2 to reproduce the original temporary-register allocation. */
                int arg0;
                int *arg1;
                __asm__("" : "+f"(f0)); /* DEBT(ORDER): Keep f0 live in a register at this instruction boundary. */
                ta2 = (u8 *)0x01B10000;
                __asm__("" : "+r"(ta2)); /* DEBT(ORDER): Keep ta2 live in a register at this instruction boundary. */
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `ta2 = (u8 *)0x01B10000`. */
                ta2 -= 0x7F00;
                __asm__("" : "+r"(ta2)); /* DEBT(ORDER): Keep ta2 live in a register at this instruction boundary. */
                f3 = -2.0453100204467773f;
                *(float *)(p7240 + 0x38) = f0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(p7240 + 0x38) = f0`. */
                tv1 = -0x3000;
                *(u8 *)(ta2 + 0x14C) = 0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(u8 *)(ta2 + 0x14C) = 0`. */
                tv0 = 0x1000;
                __asm__("" : "+r"(tv0)); /* DEBT(ORDER): Keep tv0 live in a register at this instruction boundary. */
                f1 = -35.29838562011719f;
                __asm__("" : "+f"(f1)); /* DEBT(ORDER): Keep f1 live in a register at this instruction boundary. */
                ta2 = (u8 *)0x01B00000;
                __asm__("" : "+r"(ta2)); /* DEBT(ORDER): Keep ta2 live in a register at this instruction boundary. */
                f2 = -14.0f;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `f2 = -14.0f`. */
                ta2 += 0x7FB0;
                *(float *)(p7240 + 0x30) = f3;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(p7240 + 0x30) = f3`. */
                arg0 = 16;
                __asm__("" : "+r"(arg0)); /* DEBT(ORDER): Keep arg0 live in a register at this instruction boundary. */
                *(float *)(p7240 + 0x34) = f1;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(p7240 + 0x34) = f1`. */
                arg1 = &frame.count;
                __asm__("" : "+r"(arg1)); /* DEBT(ORDER): Keep arg1 live in a register at this instruction boundary. */
                *(float *)(p7440 + 0x24) = f2;
                *(float *)(p7440 + 0x28) = 0.0f;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(p7440 + 0x28) = 0.0f`. */
                *(void **)(p7240 + 0x40) = ta2;
                *(float *)(p71f0 + 0x38) = f21;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(p71f0 + 0x38) = f21`. */
                ta2 = D_01B077A0_c;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `ta2 = D_01B077A0_c`. */
                *(float *)(p7440 + 0x20) = 0.0f;
                *(int *)(ta2 + 0x20) = tv1;
                *(int *)(ta2 + 0x24) = tv0;
                *(int *)(ta2 + 0x28) = 0;
                *(float *)(p71f0 + 0x30) = 0.0f;
                *(float *)(p71f0 + 0x34) = 0.0f;
                p = func_001E4F58(arg0, arg1);
            }
        }
        for (i = 0; i < frame.count; p++, i++) {
            register u8 *p0908 __asm__("$5") = (u8 *)0x01B00000; /* DEBT(REG): Keep p0908 in $5 to reproduce the original argument-register allocation. */
            int id = *p;
            __asm__("" : "+r"(p0908)); /* DEBT(ORDER): Keep p0908 live in a register at this instruction boundary. */
            if (id != *(int *)(p0908 + 0x908)) {
                n = p5450->count;
                for (j = 0; j < n; j++) {
                    if (id == ((Entry5450 *)((u8 *)p5450 + j * 0x290))->id) {
                        goto next_i;
                    }
                }
                switch (func_001B4E18(id)) {
                case 4202:
                case 4344:
                case 4346:
                    break;
                default:
                    func_001B5810(*p, 0);
                    break;
                }
            }
        next_i:;
        }
        obj->state++;
    }
    case 411:
        obj->f38 = 0;
        obj->state++;
    case 412:
        *(float *)(p71f0 + 0x38) -= 1.0f;
        if (obj->f38 >= 40) {
            obj->state++;
        }
        break;
    case 413:
        break;
    case 400: {
        CallMsg *m;
        int id;
        {
            u8 *t = D_01B077A0;
            register int v0 __asm__("$2") = -0x3000; /* DEBT(REG): Keep v0 in $2 to reproduce the original temporary-register allocation. */
            register int v1 __asm__("$3") = 0x1000; /* DEBT(REG): Keep v1 in $3 to reproduce the original temporary-register allocation. */
            *(int *)(t + 0x20) = v0;
            *(int *)(t + 0x24) = v1;
            *(int *)(t + 0x28) = 0;
        }
        id = func_001AF358();
        if (id == 0x024B0005 || id == 0x024F000A) {
            float f1 = -40.0f;
            float f0;
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `float f0`. */
            m = &frame.u.m0;
            f0 = -14.0f;
            arg0 = m;
            __asm__("" : "+r"(arg0)); /* DEBT(ORDER): Keep arg0 live in a register at this instruction boundary. */
            *(float *)(p71f0 + 0x38) = f1;
            *(float *)(p7440 + 0x24) = f0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(p7440 + 0x24) = f0`. */
            *(float *)(p7440 + 0x28) = 0.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(p7440 + 0x28) = 0.0f`. */
            *(float *)(p7440 + 0x20) = 0.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(p7440 + 0x20) = 0.0f`. */
            {
                register float f2 __asm__("$f2") = 400.0f; /* DEBT(REG): Keep f2 in $f2 to reproduce the original temporary-register allocation. */
                *(float *)(p71f0 + 0x30) = 0.0f;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(p71f0 + 0x30) = 0.0f`. */
                *(float *)(p71f0 + 0x34) = 0.0f;
                m->f[1] = f2;
            }
            frame.u.m0.p[0] = p5310;
            frame.u.m0.w[2] = 0;
            frame.u.m0.w[3] = 0;
            func_01B0E138(arg0);
        } else {
            float f1;
            register float f0 __asm__("$f0"); /* DEBT(REG): Keep f0 in $f0 to reproduce the original temporary-register allocation. */
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            m = &frame.u.m0;
            f1 = -80.0f;
            f0 = -14.0f;
            arg0 = m;
            __asm__("" : "+r"(arg0)); /* DEBT(ORDER): Keep arg0 live in a register at this instruction boundary. */
            *(float *)(p71f0 + 0x38) = f1;
            *(float *)(p7440 + 0x24) = f0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(p7440 + 0x24) = f0`. */
            *(float *)(p7440 + 0x28) = 0.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(p7440 + 0x28) = 0.0f`. */
            *(float *)(p7440 + 0x20) = 0.0f;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(p7440 + 0x20) = 0.0f`. */
            {
                register float f2 __asm__("$f2") = 786.0f; /* DEBT(REG): Keep f2 in $f2 to reproduce the original temporary-register allocation. */
                *(float *)(p71f0 + 0x30) = 0.0f;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(p71f0 + 0x30) = 0.0f`. */
                *(float *)(p71f0 + 0x34) = 0.0f;
                m->f[1] = f2;
            }
            frame.u.m0.p[0] = p5310;
            frame.u.m0.w[2] = 0;
            frame.u.m0.w[3] = 0;
            func_01B0E138(arg0);
        }
        {
            float *vp = frame.vec;
            register void *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
            frame.vec[0] = 0.0f;
            m->p[1] = vp;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `m->p[1] = vp`. */
            arg0 = m;
            frame.vec[1] = 0.0f;
            frame.vec[2] = 0.0f;
            frame.u.m0.p[0] = p5310;
            func_01B0DFE8(arg0);
        }

        frame.u.m0.p[0] = p5310;
        frame.u.m0.p[1] = 0;
        func_01B0DF58(m);

        frame.u.m0.p[0] = p5310;
        frame.u.m0.p[1] = r2;
        func_01B0DCF8(m);

        obj->state++;
        break;
    }
    case 401: {
        CallMsg *m = &frame.u.m0;
        m->p[0] = p5310;
        m->f[1] = 0.9f;
        func_01B0DDB0(m);
        obj->state++;
    }
    case 402:
        *(float *)(r2 + 0x34) += 7.0f;
        if (*(int *)(r2 + 0x38) & 1) {
            *(void **)(p7240 + 0x40) = D_01B00AC0;
            func_002DD0B0(p7240 + 0x30, r2 + 0x20);
            frame.u.m0.p[0] = p5310;
            frame.u.m0.p[1] = p7240;
            func_01B0DCF8(&frame.u.m0);
            obj->state++;
        }
        break;
    case 403:
        break;
    case 700: {
        u8 *p7270;
        float f50;
        u8 *c_r1;
        frame.u.m0.p[0] = p5310;
        frame.u.m0.p[1] = 0;
        {
            CallMsg *m_first = &frame.u.m0;
            __asm__ volatile("" : "+r"(m_first)); /* DEBT(ORDER): Keep m_first live in a register at this instruction boundary. */
            func_01B0DDB0(m_first);
        }

        p7270 = p71f0 + 0x80;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `p7270 = p71f0 + 0x80`. */
        f50 = 50.0f;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `f50 = 50.0f`. */
        {
            register u8 *t __asm__("$6") = D_01B06E10; /* DEBT(REG): Keep t in $6 to reproduce the original argument-register allocation. */
            func_002DD0B0(p7270, t + 0x20);

            c_r1 = (u8 *)&frame.u.m0;
            __asm__("" : "+r"(c_r1)); /* DEBT(ORDER): Keep c_r1 live in a register at this instruction boundary. */
            {
                float *vp = frame.vec;
                __asm__("" : "+r"(vp)); /* DEBT(ORDER): Keep vp live in a register at this instruction boundary. */
                frame.u.m0.p[0] = r3;
                ((CallMsg *)c_r1)->p[1] = vp;
                func_01B10C68(c_r1);
            }

            {
                float fv = frame.vec[1];
                register u8 *t8100 __asm__("$2"); /* DEBT(REG): Keep t8100 in $2 to reproduce the original temporary-register allocation. */
                float f20c;
                register u8 *arg1 __asm__("$5"); /* DEBT(REG): Keep arg1 in $5 to reproduce the original argument-register allocation. */
                register float *arg0 __asm__("$4"); /* DEBT(REG): Keep arg0 in $4 to reproduce the original argument-register allocation. */
                __asm__("" : "+f"(fv)); /* DEBT(ORDER): Keep fv live in a register at this instruction boundary. */
                t8100 = (u8 *)0x01B10000;
                __asm__("" : "+r"(t8100)); /* DEBT(ORDER): Keep t8100 live in a register at this instruction boundary. */
                f20c = 20.0f;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `f20c = 20.0f`. */
                t8100 -= 0x7F00;
                __asm__("" : "+r"(t8100)); /* DEBT(ORDER): Keep t8100 live in a register at this instruction boundary. */
                arg1 = t8100 - 0xB0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `arg1 = t8100 - 0xB0`. */
                arg0 = frame.mtx;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `arg0 = frame.mtx`. */
                *(float *)(p7240 + 0x34) = fv - f20c;
                func_002DCF48(arg0, arg1);
            }
            {
                void *arg2 = p7270;
                __asm__("" : "+r"(arg2)); /* DEBT(ORDER): Keep arg2 live in a register at this instruction boundary. */
                func_002DCE08(p7440 + 0x20, frame.mtx, arg2);
            }

            {
                register u8 *t7fb0 __asm__("$4"); /* DEBT(REG): Keep t7fb0 in $4 to reproduce the original argument-register allocation. */
                register u8 *t77a0 __asm__("$3"); /* DEBT(REG): Keep t77a0 in $3 to reproduce the original temporary-register allocation. */
                float fm400;
                t7fb0 = (u8 *)0x01B00000;
                __asm__("" : "+r"(t7fb0)); /* DEBT(ORDER): Keep t7fb0 live in a register at this instruction boundary. */
                fm400 = -400.0f;
                t7fb0 = t7fb0 + 0x7FB0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `t7fb0 = t7fb0 + 0x7FB0`. */
                t77a0 = D_01B077A0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `t77a0 = D_01B077A0`. */
                *(void **)(p71f0 + 0x40) = t7fb0;
                *(int *)(t77a0 + 0x28) = 0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(int *)(t77a0 + 0x28) = 0`. */
                *(float *)(p7240 + 0x38) = fm400;
                *(void **)(p7240 + 0x40) = t7fb0;
                *(float *)(p7240 + 0x30) = f50;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(float *)(p7240 + 0x30) = f50`. */
                *(float *)(p7240 + 0x34) = 0.0f;
                *(int *)(t77a0 + 0x20) = 0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling after `*(int *)(t77a0 + 0x20) = 0`. */
                *(int *)(t77a0 + 0x24) = 0;
            }
        }

        switch (func_001AF358()) {
        case 0x02370000:
            *(float *)(p71f0 + 0x30) = -20.0f;
            *(float *)(p71f0 + 0x34) = -100.0f;
            *(float *)(p71f0 + 0x38) = 200.0f;
            break;
        case 0x02380000:
            *(float *)(p71f0 + 0x30) = -200.0f;
            *(float *)(p71f0 + 0x34) = -100.0f;
            *(float *)(p71f0 + 0x38) = 200.0f;
            break;
        case 0x024F000A:
            *(float *)(p71f0 + 0x30) = -20.0f;
            *(float *)(p71f0 + 0x34) = -50.0f;
            *(float *)(p71f0 + 0x38) = f50;
            break;
        default:
            *(float *)(p71f0 + 0x30) = -20.0f;
            *(float *)(p71f0 + 0x34) = -50.0f;
            *(float *)(p71f0 + 0x38) = 100.0f;
            break;
        }

        if (func_001AF358() == 0x02380000) {
            int val = 2048;
            __asm__("" : "+r"(val)); /* DEBT(ORDER): Keep val live in a register at this instruction boundary. */
            frame.u.m0.p[0] = p5310;
            ((CallMsg *)c_r1)->w[1] = val;
            __asm__("" : : "m"(frame.u.m0)); /* DEBT(ORDER): Materialize the stack message before passing its aliased address to the callback. */
            func_01B0DF58(c_r1);
        } else {
            int val = 512;
            __asm__("" : "+r"(val)); /* DEBT(ORDER): Keep val live in a register at this instruction boundary. */
            frame.u.m0.p[0] = p5310;
            ((CallMsg *)c_r1)->w[1] = val;
            __asm__("" : : "m"(frame.u.m0)); /* DEBT(ORDER): Materialize the stack message before passing its aliased address to the callback. */
            func_01B0DF58(c_r1);
        }
        obj->state++;
        break;
    }
    case 701:
        break;
    case 10000:
        frame.m2 = p5310;
        func_01B0E8D8(&frame.m2);
        frame.m3 = p5310;
        func_01B0E2D8(&frame.m3);
        frame.m4 = a0->f00;
        func_01B1A098(&frame.m4);
        break;
    }

    obj->f38++;
    obj->f34++;
}
