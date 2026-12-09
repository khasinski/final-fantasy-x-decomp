#include "rcef_overlay.h"
#include "vu0.h"

void func_001A3000(int chr_id, int idx, float *out);

#define VEC3_ADD(d, a, b) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\tvadd.xyz $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)" \
                     : : "r"(d), "r"(a), "r"(b) : "memory")

/* DEBT(FAKE): Handwritten template uses mfc1 to control the emitted instructions. */
#define MFC1_NV(v, f) __asm__ volatile("mfc1 %0, %1" : "=r"(v) : "f"(f))

void func_01B01048(W3Task *t);
void func_01B00BE8(W3Task *t);

/* Launch the effect from caster joint 6 toward the average target position. */
void func_01B00D68(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float p[4];
    float c[4];
    float a[4];
    float g[4];
    float tmp[4];
    float m[20];
    float kf;
    float z;
    /* DEBT(REG): Keep h in $f2 for the assignment from 0.1f. */
    register float h __asm__("$f2");
    int ki;
    /* DEBT(REG): Keep averageBits in $2 for the MFC1_NV operands. */
    register int averageBits __asm__("$2");
    float thirty;
    int n = 60;
    /* DEBT(REG): Keep i in $18 for the test (i = 0; i < (count = D_00313CB0.target_count); i++). */
    register int i __asm__("$18");
    /* DEBT(REG): Keep dp in $21 for the assignment from a. */
    register float *dp __asm__("$21");
    /* DEBT(REG): Keep count in $2 for the test (i = 0; i < (count = D_00313CB0.target_count); i++). */
    register int count __asm__("$2");
    int clear;
    int caster = D_00313CB0.caster;

    func_001A3000(caster, 6, p);
    func_001A2E80(caster, 6, m);
    kf = -150.0f;
    /* DEBT(ORDER): Require kf at this point to constrain instruction scheduling. */
    __asm__ volatile("" : : "f"(kf));
    /* DEBT(ORDER): Require tmp, m + 8 at this point to constrain instruction scheduling. */
    __asm__ volatile("" : : "r"(tmp), "r"(m + 8));
    /* DEBT(FAKE): MFC1_NV supplies the handwritten mfc1 sequence at this use. */
    MFC1_NV(ki, kf);
    VEC3_SCALE(tmp, m + 8, ki);
    VEC3_ADD(p, p, tmp);
    kf = 20.0f;
    /* DEBT(ORDER): Require kf at this point to constrain instruction scheduling. */
    __asm__ volatile("" : : "f"(kf));
    /* DEBT(ORDER): Require tmp, m + 4 at this point to constrain instruction scheduling. */
    __asm__ volatile("" : : "r"(tmp), "r"(m + 4));
    /* DEBT(FAKE): MFC1_NV supplies the handwritten mfc1 sequence at this use. */
    MFC1_NV(ki, kf);
    VEC3_SCALE(tmp, m + 4, ki);
    VEC3_ADD(p, p, tmp);
    z = 0.0f;
    c[3] = z;
    c[2] = z;
    c[1] = z;
    c[0] = z;
    for (i = 0; i < (count = D_00313CB0.target_count); i++) {
        func_001A3000(D_00313CB0.targets[i], 0, tmp);
        VEC3_ADD(c, c, tmp);
        /* DEBT(FAKE): The empty template supplies count without an instruction defining the output. */
        __asm__("" : "=r"(count));
    }
    /* DEBT(FAKE): MFC1_NV supplies the handwritten mfc1 sequence at this use. */
    MFC1_NV(averageBits, 1.0f / (float)D_00313CB0.target_count);
    VEC3_SCALE(c, c, averageBits);
    dp = a;
    /* The original keeps this zero in s7 across the effect setup calls. */
    /* DEBT(FAKE): Handwritten template uses move to control the emitted instructions. */
    __asm__("move %0,$0" : "=r"(clear));
    VEC3_SUB(dp, c, p);
    /* DEBT(FAKE): MFC1_NV supplies the handwritten mfc1 sequence at this use. */
    MFC1_NV(ki, 1.0f / (float)n);
    VEC3_SCALE(dp, dp, ki);
    h = 0.1f;
    thirty = 30.0f;
    /* DEBT(ORDER): Keep h, thirty live across this point. */
    __asm__("" : "+f"(h), "+f"(thirty));
    g[0] = 0;
    g[1] = h;
    a[1] -= thirty * h;
    g[2] = 0;
    g[3] = 0;
    func_0019FF90(&D_00313CB0, func_01B01048);
    o->pos[0] = p[0];
    o->pos[1] = p[1];
    o->pos[2] = p[2];
    o->vel[0] = a[0];
    o->vel[1] = a[1];
    o->vel[2] = a[2];
    o->acc[0] = g[0];
    o->acc[1] = g[1];
    o->acc[2] = g[2];
    o->pos_w = 0;
    o->vel[3] = 0;
    o->acc_w = 0;
    o->scale[3] = 0;
    o->scale[0] = 0.26f;
    o->scale[1] = 0.26f;
    o->scale[2] = 0.26f;
    rcefMainKickPar(&D_00313CB0, o, 0, 2);
    func_001A1D08(t, func_01B00BE8);
    {
        /* DEBT(REG): Keep held in $23 for the value clear. */
        register int held __asm__("$23") = clear;
        /* DEBT(ORDER): Require held at this point to constrain instruction scheduling. */
        __asm__("" : : "r"(held));
    }
    func_001A1DF0(t, 54);
}
