/* tu_325 0x2b0fc0-0x2b1720: medium; ~opf (config/tu_map.tsv) */
#include "common.h"
#include "ffx/q7.h"
#include "ffx/w10.h"
#include "ffx/r6.h"
#include "ffx/v6.h"

#include "vu0.h"

int func_002B0FC0(ScriptThread *thread, int result)
{
    register u8 *base __asm__("$6") = (u8 *)thread->sub + 0x30; /* DEBT(REG): base in $6 holds the subrecord vector at offset 0x30. */
    register u32 scaleBits __asm__("$3"); /* 1/16 */ /* DEBT(REG): scaleBits in $3 holds the 1/16 scalar transferred to the vector unit. */
    register int ret __asm__("$2"); /* DEBT(REG): ret in $2 holds the command handler return value. */
    __asm__ volatile("" : "+r"(base)); /* DEBT(ORDER): Keep base live here before VU0_QMTC2_NI. */
    __asm__ volatile("lui %0, 0x3d80" : "=r"(scaleBits));
    VU0_QMTC2_NI(26, scaleBits);
    VU0_LQC2(21, 0x10, base);
    VU0_OP("vmulx.xyzw $vf21, $vf21, $vf26x");
    VU0_SQC2(21, 0x60, base);
    MIPS_MOVE(ret, result);
    return ret;
}

extern float eff_sin_t[];
void op_unit_m(void *m);
void func_002B5348(void *dst, void *m, void *rot, void *pos);
void func_002B5880(void *dst, void *m, void *src);
void func_002B5978(float *dst, float *src, float s);

int func_002B0FE8(ScriptThread *th, int a1)
{
    ScriptSub *sub = th->sub;
    register u8 *other_v0 __asm__("$2") = (u8 *)opus_no_get(R6_TH300(th), sub, *(s16 *)((u8 *)sub + 0xA0));
    register u32 ang __asm__("$6");
    register float *sin_tbl __asm__("$4");
    register float f1 __asm__("$f1");
    register float f2 __asm__("$f2");
    register float sc __asm__("$f3");
    register float f4 __asm__("$f4");
    register float f5 __asm__("$f5");
    register float f0 __asm__("$f0");
    register u8 *other __asm__("$5");
    register u32 ang2 __asm__("$2");

    ang = *(u32 *)((u8 *)sub + 0x48);
    VU0_QMTC2_NI(31, ang);
    VU0_OP("vftoi0.xyzw $vf31, $vf31");
    VU0_QMFC2_NI(ang, 31);
    sin_tbl = eff_sin_t;
    ang &= 0xFFF;
    {
        register float *p3 __asm__("$3") = &sin_tbl[ang];
        f1 = *(float *)((u8 *)sub + 0x40);
        sc = 0.0625f;
        __asm__ volatile("" : "+r"(p3), "+f"(sc));
        f5 = *p3;
    }
    __asm__ volatile("" : "+r"(other_v0), "+f"(f5));
    other = other_v0;
    f4 = *(float *)(other + 0x90);
    __asm__ volatile("" : "+f"(f4));
    ang2 = ang + 0x400;
    f0 = f5 * f1;
    __asm__ volatile("" : "+f"(f0));
    ang = ang2 & 0xFFF;
    {
        register u32 off __asm__("$3") = ang << 2;
        register float *p3 __asm__("$3");
        register int ret __asm__("$2");
        __asm__ volatile("" : "+r"(off));
        f2 = *(float *)((u8 *)sub + 0x44);
        __asm__ volatile("" : "+f"(f2));
        p3 = (float *)((u8 *)sin_tbl + off);
        __asm__ volatile("" : "+r"(p3));
        ret = a1;
        __asm__ volatile("" : "+r"(ret));
        *(float *)((u8 *)sub + 0x90) = f0 * sc + f4;
        f5 = *p3;
        *(float *)((u8 *)sub + 0x98) = f5 * f1 * sc + *(float *)(other + 0x98);
        *(float *)((u8 *)sub + 0x94) = *(float *)(other + 0x94) + f2 * sc;
        return ret;
    }
}

int func_002B10B0(ScriptThread *th, int a1)
{
    ScriptSub *sub = th->sub;
    register u8 *other_v0 __asm__("$2") = (u8 *)opus_no_get(R6_TH300(th), sub, *(s16 *)((u8 *)sub + 0xA0));
    register u32 ang __asm__("$6");
    register float *sin_tbl __asm__("$4");
    register float f1 __asm__("$f1");
    register float f2 __asm__("$f2");
    register float sc __asm__("$f3");
    register float f4 __asm__("$f4");
    register float f5 __asm__("$f5");
    register float f0 __asm__("$f0");
    register u8 *other __asm__("$5");
    register u32 ang2 __asm__("$2");

    ang = *(u32 *)((u8 *)sub + 0x48);
    VU0_QMTC2_NI(31, ang);
    VU0_OP("vftoi0.xyzw $vf31, $vf31");
    VU0_QMFC2_NI(ang, 31);
    sin_tbl = eff_sin_t;
    ang &= 0xFFF;
    {
        register float *p3 __asm__("$3") = &sin_tbl[ang];
        f1 = *(float *)((u8 *)sub + 0x40);
        sc = 0.0625f;
        __asm__ volatile("" : "+r"(p3), "+f"(sc));
        f5 = *p3;
    }
    __asm__ volatile("" : "+r"(other_v0), "+f"(f5));
    other = other_v0;
    f4 = *(float *)(other + 0x90);
    __asm__ volatile("" : "+f"(f4));
    ang2 = ang + 0x400;
    f0 = f5 * f1;
    __asm__ volatile("" : "+f"(f0));
    ang = ang2 & 0xFFF;
    {
        register u32 off __asm__("$3") = ang << 2;
        register float *p3 __asm__("$3");
        register int ret __asm__("$2");
        __asm__ volatile("" : "+r"(off));
        f2 = *(float *)((u8 *)sub + 0x44);
        __asm__ volatile("" : "+f"(f2));
        p3 = (float *)((u8 *)sin_tbl + off);
        __asm__ volatile("" : "+r"(p3));
        ret = a1;
        __asm__ volatile("" : "+r"(ret));
        *(float *)((u8 *)sub + 0x90) = f0 * sc + f4;
        f5 = *p3;
        f2 = f2 * sc;
        f0 = *(float *)(other + 0x98);
        f1 = f5 * f1;
        *(float *)((u8 *)sub + 0x94) = f2;
        *(float *)((u8 *)sub + 0x98) = f1 * sc + f0;
        return ret;
    }
}

int func_002B1170(ScriptThread *th, int a1)
{
    ScriptSub *sub = th->sub;
    u8 *s1;
    u8 *s2;
    /* DEBT(REG): temporaries pinned to the registers of the original; the empty asm statements keep its
     * instruction order (DEBT(ORDER)) */
    u32 ang;
    float *sin_tbl;
    float *p3;
    register u32 off __asm__("$3");
    register float f0 __asm__("$f0");
    float f1;
    register float f2 __asm__("$f2");
    register float f3 __asm__("$f3");
    register float sc __asm__("$f4");
    register float r __asm__("$f5");
    u32 bits;
    register float d __asm__("$f20");

    s1 = (u8 *)opus_no_get(R6_TH300(th), sub, *(s16 *)((u8 *)sub + 0xA0));
    s2 = (u8 *)opus_no_get(R6_TH300(th), sub, *(s16 *)((u8 *)sub + 0xA2));
    ang = *(u32 *)((u8 *)sub + 0x48);
    VU0_FTOI0(ang, ang);
    sin_tbl = eff_sin_t;
    ang &= 0xFFF;
    off = ang << 2;
    r = *(float *)((u8 *)sub + 0x40);
    __asm__ volatile("" : "+f"(r));
    p3 = (float *)((u8 *)sin_tbl + off);
    sc = 0.0625f;
    f0 = *p3;
    ang += 0x400;
    f1 = *(float *)(s1 + 0x90);
    __asm__ volatile("" : "+f"(f0), "+f"(f1), "+r"(ang));
    ang &= 0xFFF;
    f0 *= r;
    off = ang << 2;
    p3 = (float *)((u8 *)sin_tbl + off);
    __asm__ volatile("" : "+r"(p3));
    f2 = *(float *)((u8 *)sub + 0x44);
    __asm__ volatile("" : "+f"(f0), "+f"(f2), "+r"(p3));
    f0 *= sc;
    f2 *= sc;
    f0 += f1;
    *(float *)((u8 *)sub + 0x90) = f0;
    f0 = *p3;
    f1 = *(float *)(s1 + 0x98);
    f0 *= r;
    f0 *= sc;
    f0 += f1;
    *(float *)((u8 *)sub + 0x98) = f0;
    f1 = *(float *)(s1 + 0x94);
    f1 += f2;
    *(float *)((u8 *)sub + 0x94) = f1;
    f2 = *(float *)(s2 + 0x98);
    f3 = *(float *)(s1 + 0x98);
    __asm__ volatile("" : "+f"(f2), "+f"(f3));
    f0 = *(float *)(s2 + 0x90);
    f1 = *(float *)(s1 + 0x90);
    __asm__ volatile("" : "+f"(f0), "+f"(f1), "+f"(f2), "+f"(f3));
    f2 -= f3;
    f0 -= f1;
    f2 *= f2;
    f0 *= f0;
    f0 += f2;
    VU0_SQRT(bits, f0);
    MIPS_ASM_MTC1(d, bits);
    f1 = *(float *)((u8 *)sub + 0x30);
    r *= sc;
    f1 *= sc;
    f0 = d + f1;
    if (r < f0) {
        *(u16 *)((u8 *)sub + 0xB0) &= 0xDFFF;
    } else {
        *(u16 *)((u8 *)sub + 0xB0) |= 0x2000;
    }
    return a1;
}


int func_002B12D8(void *a0, int a1)
{
    s8 *s = *(s8 **)((u8 *)a0 + 0x220);
    float f0 = *(float *)(s + s[0xA0]);
    register float f6 __asm__("$f6") = *(float *)(s + s[0xA1]);
    register float f5 __asm__("$f5") = (s[0xA2] != 0) ? *(float *)(s + s[0xA2]) : 0.0f;
    int ang = (int)f0 & 0xFFF;
    register float x __asm__("$f3") = *(float *)(s + 0x40);
    register float sc __asm__("$f2") = 0.0625f;
    register float z __asm__("$f4") = *(float *)(s + 0x48);
    register float y __asm__("$f1") = *(float *)(s + 0x44);
    register float s0 __asm__("$f0") = eff_sin_t[ang];

    *(float *)(s + 0x90) = (s0 * f6 + x) * sc;
    *(float *)(s + 0x98) = (eff_sin_t[(ang + 0x400) & 0xFFF] * f6 + z) * sc;
    *(float *)(s + 0x94) = (y + f5) * sc;
    return a1;
}

int func_002B1390(void *a0, int a1)
{
    s8 *s = *(s8 **)((u8 *)a0 + 0x220);
    float f0 = *(float *)(s + s[0xA0]);
    register float f6 __asm__("$f6") = *(float *)(s + s[0xA1]);
    register float f5 __asm__("$f5") = (s[0xA2] != 0) ? *(float *)(s + s[0xA2]) : 0.0f;
    int ang = (int)f0 & 0xFFF;
    register float y __asm__("$f3") = *(float *)(s + 0x44);
    register float sc __asm__("$f2") = 0.0625f;
    register float x __asm__("$f4") = *(float *)(s + 0x40);
    register float z __asm__("$f1") = *(float *)(s + 0x48);
    register float s0 __asm__("$f0") = eff_sin_t[ang];

    *(float *)(s + 0x94) = (s0 * f6 + y) * sc;
    *(float *)(s + 0x90) = (eff_sin_t[(ang + 0x400) & 0xFFF] * f6 + x) * sc;
    *(float *)(s + 0x98) = (z + f5) * sc;
    return a1;
}

int opf_sph(void *a0, int a1)
{
    u8 *s2 = *(u8 **)((u8 *)a0 + 0x220);
    u8 *s3 = (u8 *)a0 + 0x40;
    u8 *s1 = (u8 *)opus_no_get((u8 *)a0 + 0x300, s2, *(s16 *)(s2 + 0xA0));
    u_long128 q;
    u64 lo;
    u32 z;

    op_unit_m(a0);
    func_002B5348(a0, a0, s2 + 0x30, s1 + 0x90);
    func_002B5978((float *)s3, (float *)(s2 + 0x40), 0.0625f);
    func_002B5880(s3, a0, s3);
    q = *(u_long128 *)s3;
    __asm__ volatile("sd %1, 0x90(%0)" : : "r"(s2), "r"(q) : "memory");
    __asm__ volatile("pextuw %0, $0, %1" : "=&r"(z) : "r"(q));
    *(u32 *)(s2 + 0x98) = z;
    return a1;
}

int func_002B1500(void *a0, int a1)
{
    register u8 *s0 __asm__("$16") = *(u8 **)((u8 *)a0 + 0x220);
    u8 *s1 = (u8 *)a0 + 0x300;
    u8 *t1;
    u8 *t2;
    register u8 *dst __asm__("$5");
    register u8 *p1 __asm__("$18");
    register u8 *p2 __asm__("$4");
    register u64 q __asm__("$2");
    register u32 z __asm__("$2");

    {
        s16 idx1 = *(s16 *)(s0 + 0xA0);
        register u8 *r5 __asm__("$5") = s0;
        __asm__("" : "+r"(r5) : "r"(idx1));
        t1 = (u8 *)opus_no_get(s1, r5, idx1);
    }
    {
        register int idx2 __asm__("$6") = *(s16 *)(s0 + 0xA2);
        register u8 *r5 __asm__("$5");
        __asm__("" : "+r"(t1) : "r"(idx2));
        r5 = s0;
        __asm__("" : "+r"(r5) : "r"(t1));
        t2 = (u8 *)opus_no_get(s1, r5, idx2);
    }
    dst = s0 + 0x90;
    __asm__ volatile("" : "+r"(dst));
    p1 = t1 + 0x90;
    p2 = t2 + 0x90;
    s0 += 0x40;
    __asm__ volatile("" : "+r"(p1), "+r"(p2), "+r"(s0));
    q = 0x3B800000;
    VU0_LQC2(20, 0, s0);
    VU0_LQC2(22, 0, p1);
    VU0_LQC2(23, 0, p2);
    VU0_QMTC2_NI(31, q);
    VU0_OP("vsub.xyz $vf30, $vf23, $vf22");
    VU0_OP("vmulx.xyz $vf30, $vf30, $vf20x");
    VU0_OP("vmulx.xyz $vf30, $vf30, $vf31x");
    VU0_OP("vadd.xyz $vf30, $vf30, $vf22");
    VU0_QMFC2_NI(q, 30);
    *(u64 *)dst = q;
    MMI_OP2Z("pextuw", z, q);
    *(u32 *)(dst + 8) = z;
    return a1;
}

int func_002B15B0(void *a0, int a1)
{
    u8 *s0 = *(u8 **)((u8 *)a0 + 0x220);
    u8 *t1 = (u8 *)opus_no_get((u8 *)a0 + 0x300, s0, *(s16 *)(s0 + 0xA0));
    register float x __asm__("$f1") = *(float *)(s0 + 0xA4);
    register u8 *dst __asm__("$6");
    register u8 *p1 __asm__("$5");
    register u8 *pf __asm__("$4");
    register u64 q __asm__("$2");

    __asm__ volatile("" : "+f"(x));
    dst = s0 + 0x90;
    __asm__ volatile("" : "+r"(dst));
    p1 = t1 + 0x90;
    pf = s0 + 0x40;
    __asm__ volatile("" : "+r"(p1), "+r"(pf));
    *(float *)a0 = x;
    *(float *)((u8 *)a0 + 4) = *(float *)(s0 + 0x44);
    *(float *)((u8 *)a0 + 8) = *(float *)(s0 + 0x48);
    __asm__ volatile("" ::: "memory");
    q = 0x3B800000;
    VU0_LQC2(20, 0, pf);
    VU0_LQC2(22, 0, a0);
    VU0_LQC2(23, 0, p1);
    VU0_QMTC2_NI(31, q);
    VU0_OP("vsub.xyz $vf30, $vf23, $vf22");
    VU0_OP("vmulx.xyz $vf30, $vf30, $vf20x");
    VU0_OP("vmulx.xyz $vf30, $vf30, $vf31x");
    VU0_OP("vadd.xyz $vf30, $vf30, $vf22");
    VU0_QMFC2_NI(q, 30);
    __asm__ volatile("sd %1, 0(%0)" : : "r"(dst), "r"(q) : "memory");
    __asm__ volatile("pextuw %0, $0, %1" : "=r"(q) : "r"(q));
    __asm__ volatile("sw %1, 8(%0)" : : "r"(dst), "r"(q) : "memory");
    return a1;
}

extern char D_00575AC0[];
void func_00120108(char *fmt, ...);
void func_002EA328(int status) __attribute__((noreturn));
void op_spline_xyz(void *dst, float t, int a, int b, s16 n);
void func_002B5978(float *dst, float *src, float s);

typedef struct SplRec {
    s16 h0;
    u8 pad2[5];
    s8 b7;
    int w8;
    int wC;
} SplRec;

void opf_spl_gw(void *a0)
{
    s8 *sub = *(s8 **)((u8 *)a0 + 0x220);
    u8 *base = (u8 *)opus_no_get((u8 *)a0 + 0x300, sub, *(s16 *)(sub + 0xA0));
    SplRec *sp = *(SplRec **)(base + 0xBC);

    if (sp == 0) {
        func_00120108(D_00575AC0);
        func_002EA328(1);
    }
    op_spline_xyz(a0, *(float *)(sub + sub[0xA2]) * (1.0f / 256.0f), sp->w8, sp->wC, sp->h0);
    if (sp->b7 != 0) {
        func_002B5978((float *)(sub + 0x90), (float *)a0, 16.0f);
    } else {
        func_002B5978((float *)(sub + 0x90), (float *)a0, 1.0f);
    }
}
