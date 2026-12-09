/* tu_323 0x2ac750-0x2ae320: low; ~opp (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/r7.h"
#include "ffx/q7.h"
#include "ffx/v6.h"
#include "ffx/w10.h"
#include "ffx/r6.h"
#include "ffx/g4.h"
#include "opp_anim.h"

typedef struct { u_long128 q[4]; } OppM64;
typedef struct {
    u8 pad00[0x1C];
    s16 *p1C;
    u8 *p20;
    u8 pad24[0x2C];
    u8 *p50;
} OppRes750;
extern OppRes750 *_opp_D_0054D5E8[] __asm__("D_0054D5E8");
extern u8 _opp_D_00764990[] __asm__("D_00764990");
extern OppM64 _opp_D_004F3FD0 __asm__("D_004F3FD0");
extern OppM64 _opp_D_004F4010 __asm__("D_004F4010");
extern OppM64 _opp_D_004F4050 __asm__("D_004F4050");
extern void (*_opp_D_003736C0[])(u8 *, OppRes750 *) __asm__("D_003736C0");
u8 *_opp750_func_002B3888(int n) __asm__("func_002B3888");
void _opp750_func_002B39C0(int n) __asm__("func_002B39C0");
int _opp_Sg_GetCurExecFrames(void) __asm__("Sg_GetCurExecFrames");
int _opp_MsBattleChrStart(void) __asm__("MsBattleChrStart");

/* 4x4 matrix copy; the original is an asm block with scratch registers $2..$5 */
#define OPP_M_COPY(d_, s_) \
    do { \
        MMI_ASM_LQ_IN2(2, 0, 1, d_, s_); \
        MMI_ASM_LQ(3, 0x10, s_); \
        MMI_ASM_LQ(4, 0x20, s_); \
        MMI_ASM_LQ(5, 0x30, s_); \
        MMI_ASM_SQ(2, 0, d_); \
        MMI_ASM_SQ(3, 0x10, d_); \
        MMI_ASM_SQ(4, 0x20, d_); \
        MMI_ASM_SQ(5, 0x30, d_); \
    } while (0)

void func_002AC750(u16 id)
{
    /* DEBT(REG): callee-saved registers pinned (the per-instruction copy macros change the allocation priorities) */
    u8 *th = _opp750_func_002B3888(0x400);
    register OppRes750 *r __asm__("$18");
    register u8 *base __asm__("$21");
    register OppM64 *m __asm__("$19");
    register s16 *seq __asm__("$20");
    s32 i;
    u8 *sub;
    u32 c;
    OppM64 *src;
    OppM64 *p4010;

    {
        /* DEBT(ORDER): address halves written apart to keep the original instruction order */
        u8 *z;
        u8 *tab;
        s32 x = id << 2;
        MIPS_LUI_HI(tab, D_0054D5E8);
        z = th + 0x210;
        MIPS_ADDIU_LO(tab, tab, D_0054D5E8);
        x += (s32)tab;
        r = *(OppRes750 **)x;
        base = r->p20;
        MMI_SQ_ZERO(0, z);
    }
    if ((_opp_D_00764990[0] & _opp_D_00764990[1]) || _opp_Sg_GetCurExecFrames() == 0) {
        *(s16 *)(th + 0x212) = 1;
    } else {
        *(s16 *)(th + 0x212) = 0;
    }
    if (_opp_MsBattleChrStart()) {
        th[0x21E] = 1;
    }
    OPP_M_COPY(th + 0x280, &_opp_D_004F3FD0);
    MIPS_LUI_HI(src, D_004F4010);
    m = (OppM64 *)(th + 0x2C0);
    MIPS_ADDIU_LO(src, src, D_004F4010);
    OPP_M_COPY(m, src);
    {
        s32 h = *(s16 *)(th + 0x218);
        seq = r->p1C;
        i = seq[h];
    }
    if (i >= 0) {
        p4010 = src;
        do {
        s32 n;
        *(s16 *)(th + 0x214) = i;
        {
            s32 off = i << 8;
            sub = base + off;
        }
        *(u8 **)(th + 0x220) = sub;
        if (sub[0x19] & 0x80) {
            OPP_M_COPY(m, &_opp_D_004F4050);
        }
        c = sub[0xBB];
        if (c & 0x80) {
            u8 *p50 = r->p50;
            register void (**tb)(u8 *, OppRes750 *) __asm__("$2");
            c &= 0x7F;
            tb = *(void (***)(u8 *, OppRes750 *))(p50 + 0x78);
            tb[c](th, r);
        } else {
            _opp_D_003736C0[c](th, r);
            /* DEBT(REG): no code; extra references that give the hoisted table address its original priority */
            __asm__("" : : "r"(_opp_D_003736C0));
            __asm__("" : : "r"(_opp_D_003736C0));
            __asm__("" : : "r"(_opp_D_003736C0));
            __asm__("" : : "r"(_opp_D_003736C0));
            __asm__("" : : "r"(_opp_D_003736C0));
        }
        n = *(u16 *)(th + 0x218) + 1;
        *(s16 *)(th + 0x218) = n;
        if (sub[0x19] & 0x80) {
            OPP_M_COPY(m, p4010);
        }
        i = seq[(s16)n];
        } while (i >= 0);
    }
    _opp750_func_002B39C0(0x400);
}


extern u8 _anm_drawoff[] __asm__("owu_chr_drawoff_back");
void _anm_func_002B5880(void *dst, void *m, void *src) __asm__("func_002B5880");
void _anm_func_002B52C0(void *a, void *b, void *c) __asm__("func_002B52C0");
void _anm_op_rot_m_z(void *a, void *b, float f) __asm__("op_rot_m_z");
void _anm_func_002B56D8(void *a, void *b, void *c) __asm__("func_002B56D8");
void _anm_op_m_copy(void *a, void *b) __asm__("op_m_copy");
void _anm_opus_draw_off(void *o, s32 id) __asm__("opus_draw_off");
s32 _anm_func_002CD590(void *a, void *b) __asm__("func_002CD590");

/* one float of the sub, clamped to 0..255 and stored as a byte (alpha); a plain block, not do/while(0): a loop end
 * would get an 8-byte label alignment */
#define ANM_CLAMP_BYTE(src_, off_, dst_) \
    { \
        register u32 v_ __asm__("$2"); \
        register u32 k_ __asm__("$3"); \
        MIPS_ASM_LW(v_, off_, src_); \
        k_ = 0x437F0000; \
        VU0_QMTC2_NI(31, v_); \
        VU0_CTC2_NI(21, k_); \
        VU0_OP("vsub.xyzw $vf30, $vf0, $vf0"); \
        VU0_OP("vminii.xyzw $vf31, $vf31, I"); \
        VU0_OP("vmax.xyzw $vf31, $vf31, $vf30"); \
        VU0_OP("vftoi0.xyzw $vf31, $vf31"); \
        VU0_QMFC2_NI(v_, 31); \
        MIPS_ASM_SB(v_, 7, dst_); \
    }

void opp_anm(u8 *th, u8 *b)
{
    /* DEBT(REG): callee-saved registers pinned as in the original */
    u8 *sub = *(u8 **)(th + 0x220);
    /* DEBT(REG): destination operand of the original asm blocks, prepared at function entry */
    u8 *dst = th;
    s8 *t;
    float f0;
    s32 c;
    float rot;
    register u8 *m80 __asm__("$19");
    register u8 *m80b __asm__("$22");
    register u8 *p __asm__("$16");
    u8 *m2C0;

    *(u32 *)(th + 4) = *(u32 *)(sub + 0xC8);
    {
        s32 h = *(s16 *)(sub + 0xF2);
        t = (s8 *)(sub + 0xA8);
        c = t[0];
        f0 = (float)h;
        h = *(s16 *)(sub + 0xF4);
        rot = (float)h;
    }
    switch (c) {
    case 1:
        f0 = *(float *)(sub + 0x3C);
        break;
    case 2:
        ANM_CLAMP_BYTE(sub, 0x3C, dst)
        break;
    }
    switch (t[1]) {
    case 1:
        f0 = *(float *)(sub + 0x4C);
        break;
    case 2:
        ANM_CLAMP_BYTE(sub, 0x4C, dst)
        break;
    }
    m80 = th + 0x80;
    {
        u32 c0 = *(u16 *)(sub + 0xC0);
        u32 d0 = *(u32 *)(sub + 0xD0);
        *(u16 *)(th + 2) = c0;
        *(u32 *)(th + 8) = d0;
    }
    m80b = m80;
    op_unit_m_scale(m80, f0 * 0.000244140625f);
    if (t[2] != 0) {
        _anm_func_002B52C0(m80, m80, sub + 0x30);
    } else if (rot != 0.0f) {
        _anm_op_rot_m_z(m80, m80, rot);
    }
    MMI_ASM_LQ(2, 0x90, sub);
    MMI_ASM_SQ(2, 0x40, th);
    {
        /* DEBT(REG): the result is moved to its argument register first */
        void *l = opus_local_get((ScriptThread *)th, (ScriptSub *)sub);
        __asm__ volatile("" : "+r"(l));
        _anm_func_002B5880(th + 0xB0, l, th + 0x40);
    }
    __asm__ volatile(""); /* DEBT(ORDER) */
    p = th + 0xC0;
    if (*(u16 *)(sub + 0xC0) & 0x100) {
        float k = 0.0625f;
        float x = *(float *)(th + 0xB0);
        float y = *(float *)(th + 0xB4);
        float z = *(float *)(th + 0xB8);
        *(float *)(th + 0xB0) = x + *(float *)(sub + 0x30) * k;
        *(float *)(th + 0xB4) = y + *(float *)(sub + 0x34) * k;
        *(float *)(th + 0xB8) = z + *(float *)(sub + 0x38) * k;
    }
    m2C0 = th + 0x2C0;
    {
        /* DEBT(REG): third argument loaded first */
        u8 *a2 = m80b;
        __asm__ volatile("" : "+r"(a2));
        _anm_func_002B56D8(p, m2C0, a2);
    }
    {
        register u32 v __asm__("$3") = *(u32 *)(b + 0x54); /* DEBT(REG) */
        *(u8 **)(th + 0x10) = p;
        *(u32 *)(th + 0x14) = v;
    }
    p = th + 0x100;
    if (*(s16 *)(sub + 0xC6) != 0) {
        {
            u8 *a1 = m80;
            __asm__ volatile("" : "+r"(a1));
            *(u8 **)(th + 0x1C) = p;
            _anm_op_m_copy(p, a1);
        }
        *(float *)(th + 0x138) += (float)*(s16 *)(sub + 0xC6) * 0.0625f;
        _anm_func_002B56D8(p, m2C0, p);
    } else {
        *(u8 **)(th + 0x1C) = 0;
    }
    *(u16 *)(th + 0xC) = *(u16 *)(sub + 0xC4);
    if (*(s16 *)(th + 0x212) == 0) {
        u8 *a = *(u8 **)(sub + 0xE0);
        *(u16 *)(sub + 0xEE) -= *(u16 *)(sub + 0xF0);
        if (*(s16 *)(sub + 0xEE) == 0) {
            register s32 n1 __asm__("$2") = *(u16 *)(sub + 0xEC) + 1; /* DEBT(REG) */
            u32 n;
            register s16 *e __asm__("$2"); /* DEBT(REG) */
            *(u16 *)(sub + 0xEC) = n1;
            n = n1 & 0xFFFF;
            if ((s32)n >= *(s16 *)(a + 4)) {
                if (*(s8 *)(a + ((n - 1) & 0xFFFF) * 8 + 0x14) & 0x80) {
                    *(u16 *)(sub + 0xEC) = 0;
                zero:
                    n = 0;
                } else {
                    if (*(u16 *)(sub + 0xC0) & 0x8000) {
                        *(u16 *)(sub + 0xEC) = 0;
                        goto zero;
                    }
                    _anm_opus_draw_off(b, *(s16 *)(th + 0x214));
                    --*(u16 *)(th + 0x218);
                    *(u16 *)(sub + 0xB0) |= 0x8000;
                    return;
                }
            }
            e = (s16 *)(a + (n * 8 + 0x10));
            __asm__ volatile("" : "+r"(e));
            *(s16 **)(sub + 0xE4) = e;
            *(s32 *)(sub + 0xE8) = e[0] + (s32)a;
            __asm__ volatile(""); /* DEBT(ORDER) */
            {
                register u32 w __asm__("$2") = (u16)e[1]; /* DEBT(REG) */
                *(u16 *)(sub + 0xEE) = w;
            }
        }
    }
    if (!(_anm_drawoff[sub[0x18]] & sub[0xB3])) {
        *(s32 *)(b + 0x54) = _anm_func_002CD590(*(void **)(sub + 0xE8), th);
    }
}


extern u8 _acd_drawoff[] __asm__("owu_chr_drawoff_back");
void _acd_func_002B5880(void *dst, void *m, void *src) __asm__("func_002B5880");
void _acd_func_002B56D8(void *a, void *b, void *c) __asm__("func_002B56D8");
void _acd_op_m_copy(void *a, void *b) __asm__("op_m_copy");
u8 *_acd_func_002CD590(u32 a, void *b) __asm__("func_002CD590");

/* DEBT(FAKE): values the original keeps in stack slots (spilled by its register allocator) and reloads at each use.
 * Not volatile: the epilogue sharing of the early returns depends on plain memory accesses. */
typedef struct {
    u8 *b;
    u8 *dst;
    u8 *base;
    void *l;
    s32 i;
    s32 j;
    u32 k;
    s32 n;
} AcdSpill;
/* DEBT(FAKE): empty asm statement that makes the compiler forget the spill-slot contents (forces the reload) */
#define ACD_MEM() __asm__ volatile("" : : : "memory")
/* DEBT(FAKE): one union type for the type-punned accesses the original does not disambiguate */
typedef union {
    s16 h;
    u8 *p;
} AcdAny;
/* DEBT(FAKE): volatile read of a spill slot (reload at this use) */
#define ACD_V(T, x) (*(T volatile *)&(x))
/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define ACD_SEQ() __asm__ volatile("")
/* DEBT(FAKE): assembler directives only (no instruction). The original asm block was written in noreorder mode and
 * its `b` has the `vdiv` of the other path in the delay slot, so the vdiv ALSO EXECUTES on the zero path, which the
 * C below does not say (harmless: Q is not read on that path). That single vdiv is both the delay slot of `b` and the
 * target of the `bnez`; gas in reorder mode never emits that (it swaps to `b; vmove`, LEV 2) and gcc never puts an
 * asm statement or label in a filled slot, so honest C must run vdiv on both paths explicitly, which gives two
 * vdivs, 308 instead of 307 instructions (LEV 11). Kept by user decision (2026-12-08). */
#define ACD_NOREORDER() __asm__ volatile(".set noreorder")
#define ACD_REORDER() __asm__ volatile(".set reorder")

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for assembler delay-slot control, explicit nop padding. */
void func_002ACD20(u8 *th_, u8 *b_)
{
    AcdSpill sp;
    /* DEBT(REG): long-lived values pinned to the registers of the original */
    register u8 *th __asm__("$17") = th_;
    u8 *sub;
    u8 *res;
    register u8 *w __asm__("$19");
    register s32 n0 __asm__("$16");
    register u8 *m100 __asm__("$16");
    register u8 *m2C0 __asm__("$18");
    register u32 idx __asm__("$21");
    s32 s7;
    u8 *pkt; /* not pinned: $30 (frame pointer) liveness is not tracked for explicit register variables */
    float t;
    float dt;
    u8 *other;
    register s32 a2 __asm__("$6");
    register s32 a1 __asm__("$5");
    float f3;
    u32 cnt;
    u8 *rv;

    sub = *(u8 **)(th + 0x220);
    sp.b = b_;
    {
        register u32 m __asm__("$5") = sub[0xB3];
        register u32 ix __asm__("$3") = sub[0x18];
        register u8 *tb __asm__("$4");
        MIPS_LUI_HI(tb, owu_chr_drawoff_back);
        MIPS_ADDIU_LO(tb, tb, owu_chr_drawoff_back);
        if (*(u8 *)(ix + (u32)tb) & m) {
            return;
        }
    }
    res = *(u8 **)(sub + 0xBC);
    {
        u32 k;
        register u8 *bb __asm__("$4");
        register u8 *bs __asm__("$5");
        u8 *o;
        u32 h;
        k = 0x70000000;
        sp.k = k;
        ACD_MEM();
        bb = sp.b;
        bs = res + 0x10;
        k |= 0x3F00;
        o = *(u8 **)(bb + 0x20);
        sp.base = bs;
        sp.k = k;
        h = *(u16 *)(res + 0xA);
        ACD_SEQ();
        cnt = *(u16 *)(res + 8);
        ACD_SEQ();
        h <<= 8;
        other = o + h;
    }
    if (cnt == 0) {
        return;
    }
    f3 = *(float *)(sub + 0x30);
    a2 = (s32)f3;
    if (a2 <= 0) {
        return;
    }
    a1 = (s32)*(float *)(sub + 0x4C);
    {
        s32 nv = a2 - a1;
        sp.n = nv;
        n0 = nv;
        if (nv <= 0) {
            return;
        }
    }
    {
        u32 x;
        register u32 dv __asm__("$3");
        float s;
        float k;
        register float zero __asm__("$f4");
        register float f2 __asm__("$f2");
        register u32 r __asm__("$4");
        register u8 *bp __asm__("$4");
        register u8 *p __asm__("$3");
        float f1;
        float fa;
        register float f0 __asm__("$f0");
        u32 e4;

        x = *(u16 *)(res + 6);
        w = th + 0x140;
        dv = *(u16 *)(res + 4);
        x -= cnt;
        s = *(float *)(sub + 0x34);
        x += 1;
        k = 0.00390625f;
        x &= 0xFFFF;
        r = x % dv;
        __asm__("" : "+r"(r)); /* DEBT(REG): non-volatile empty asm, keeps the value in its pinned register */
        dt = s * k;
        zero = 0.0f;
        t = dt * f3;
        x = r << 4;
        __asm__("lw %0, %1" : "=r"(bp) : "m"(sp.base)); /* DEBT(FAKE): reload of the spilled base pointer */
        p = bp + x;
        __asm__("" : "+r"(p));
        f2 = *(float *)(p + 0xC);
        if (zero < dt) {
            if (f2 < t) {
                dt = f2 / f3;
            }
        } else {
            dt = zero;
        }
        f1 = *(float *)(other + 0x3C);
        fa = (float)a1;
        f0 = *(float *)(sub + 0x3C);
        e4 = *(u32 *)(sub + 0xE4);
        f1 -= f0;
        *(u32 *)(w + 8) = e4;
        f1 /= f3;
        *(float *)(w + 4) = f1;
        f1 *= fa;
        f0 = *(float *)(other + 0x3C);
        f0 -= f1;
        *(float *)(w + 0) = f0;
    }
    {
        u32 c0;
        register u32 c1 __asm__("$3");
        ACD_SEQ();
        c0 = *(u32 *)(other + 0xC8);
        c1 = *(u32 *)(sub + 0xC8);
        *(u32 *)(w + 0x10) = c0;
        MMI_OP2Z("pextlb", c0, c0);
        MMI_OP2Z("pextlh", c0, c0);
        MMI_OP2Z("pextlb", c1, c1);
        MMI_OP2Z("pextlh", c1, c1);
        VU0_QMTC2_NI(29, a2);
        VU0_QMTC2_NI(30, c1);
        VU0_QMTC2_NI(31, c0);
        VU0_OP("vitof0.xyzw $vf29, $vf29");
        VU0_OP("vitof0.xyzw $vf30, $vf30");
        VU0_OP("vitof0.xyzw $vf31, $vf31");
        VU0_OP("vdiv Q, $vf0w, $vf29x");
        VU0_OP("vsub.xyzw $vf28, $vf30, $vf31");
        VU0_QMTC2_NI(27, a1);
        VU0_OP("vitof0.xyzw $vf27, $vf27");
        VU0_OP("vwaitq");
        VU0_OP("vmulq.xyzw $vf28, $vf28, Q");
        VU0_SQC2(28, 0x20, w);
        VU0_OP("vmulx.xyzw $vf28, $vf28, $vf27x");
        VU0_OP("vadd.xyzw $vf31, $vf31, $vf28");
        VU0_SQC2(31, 0x10, w);
    }
    sp.dst = th;
    t = 0.0f;
    {
        void *l;
        u32 c80;
        u8 *m80;
        register u32 c4 __asm__("$2");
        register u8 *bb __asm__("$5");
        l = opus_local_get((ScriptThread *)th, (ScriptSub *)sub);
        sp.l = l;
        {
            u8 *m40 = th + 0x40;
            __asm__ volatile("" : "+r"(m40));
            sp.i = 0;
            ACD_SEQ();
            sp.j = 0;
            _acd_op_m_copy(m40, l);
        }
        *(u32 *)(th + 8) = 0;
        ACD_SEQ();
        c80 = 0x80;
        *(u16 *)(th + 2) = c80;
        ACD_SEQ();
        m80 = th + 0x80;
        c4 = *(u32 *)(sub + 0xC4);
        ACD_SEQ();
        th[0x18] = 0;
        *(u8 **)(th + 0x10) = m80;
        *(u32 *)(th + 0xC) = c4;
        idx = *(u16 *)(res + 6);
        bb = ACD_V(u8 *, sp.b);
        pkt = *(u8 **)(bb + 0x54);
    }
    if (n0 > 0) {
        u32 d;
        register u32 a0 __asm__("$4");
        u8 *base;
        u8 *q;

        d = *(u16 *)(res + 4);
        s7 = idx - 1;
        goto top;
    next:
        d = *(u16 *)(res + 4);
        goto top;
    skip:
        s7 = a0 - 1;
    top:
        __asm__ volatile("" : "+r"(s7));
        a0 = s7 & 0xFFFF;
        {
            u32 r = a0 % d;
            base = ACD_V(u8 *, sp.base);
            r <<= 4;
            q = base + r;
        }
        {
            register float fq __asm__("$f2") = *(float *)(q + 0xC);
            if (!(t <= fq)) {
                goto other_path;
            }
        }
        {
            register u32 r __asm__("$2") = idx % d;
            u32 kk = ACD_V(u32, sp.k);
            register u8 *p __asm__("$3");
            long z;
            r <<= 4;
            p = base + r;
            VU0_LQC2_IN3(31, 0, p, q, kk);
            VU0_LQC2(30, 0, q);
            MIPS_MFC1(z, t);
            VU0_QMTC2_NI(28, z);
            VU0_OP("vsub.xyz $vf26, $vf30, $vf31");
            VU0_OP("vmul.xyz $vf29, $vf26, $vf26");
            VU0_OP("vaddy.x $vf29, $vf29, $vf29y");
            VU0_OP("vaddz.x $vf29, $vf29, $vf29z");
            VU0_OP("vsqrt Q, $vf29x");
            VU0_OP("vsubw.x $vf27, $vf28, $vf31w");
            VU0_OP("vwaitq");
            VU0_OP("vaddq.x $vf29, $vf0, Q");
            VU0_QMFC2_NI(z, 29);
            if ((s32)z != 0) {
                goto nz;
            }
            VU0_OP("vmove.xyzw $vf26, $vf0");
            ACD_NOREORDER();
            goto join;
        nz:
            VU0_OP("vdiv Q, $vf27x, $vf29x");
            ACD_REORDER();
            VU0_OP("vwaitq");
            VU0_OP("vmulq.xyz $vf26, $vf26, Q");
        join:
            VU0_OP("vadd.xyz $vf26, $vf26, $vf31");
            VU0_SQC2(26, 0xF0, th);
            MIPS_NOP();
        }
        m100 = th + 0x100;
        m2C0 = th + 0x2C0;
        op_unit_m_scale(m100, *(float *)w * 0.000244140625f);
        _acd_func_002B5880(th + 0x130, ACD_V(void *, sp.l), th + 0xF0);
        {
            u8 *m80a = th;
            m80a += 0x80;
            _acd_func_002B56D8(m80a, m2C0, m100);
        }
        {
            register u8 *a0m __asm__("$4") = m100;
            if (((AcdAny *)(sub + 0xC6))->h != 0) {
                register float k16 __asm__("$f0");
                register float cv __asm__("$f2");
                __asm__ volatile("" : "+r"(a0m));
                ((AcdAny *)(th + 0x1C))->p = m100;
                {
                    register u8 *a1m __asm__("$5");
                    u8 *a2m;
                    s32 h;
                    float f1v;
                    k16 = 0.0625f;
                    __asm__ volatile("" : "+f"(k16));
                    a1m = m2C0;
                    ACD_SEQ();
                    h = ((AcdAny *)(sub + 0xC6))->h;
                    a2m = a0m;
                    f1v = *(float *)(th + 0x138);
                    cv = (float)h;
                    *(float *)(th + 0x138) = f1v + cv * k16;
                    _acd_func_002B56D8(a0m, a1m, a2m);
                }
            } else {
                *(u8 **)(th + 0x1C) = 0;
            }
        }
        *(u8 **)(th + 0x14) = pkt;
        ACD_SEQ();
        {
            u32 md;
            register u8 *dst __asm__("$4");
            u32 c;
            {
                u32 fr = *(u32 *)(w + 8);
                u32 dv = *(u16 *)(sub + 0xE8);
                register u32 *tbl __asm__("$3");
                u32 r;
                fr >>= 8;
                r = fr % dv;
                tbl = *(u32 **)(sub + 0xE0);
                md = *(u32 *)((r << 2) + (u32)tbl);
            }
            ACD_SEQ();
            dst = ACD_V(u8 *, sp.dst);
            VU0_LQC2_OFF_IN3(31, 0x10, 0, w, dst, md);
            VU0_LQC2(30, 0x20, w);
            VU0_OP("vftoi0.xyzw $vf29, $vf31");
            VU0_OP("vadd.xyzw $vf28, $vf31, $vf30");
            VU0_QMFC2_NI(c, 29);
            MMI_OP2Z("ppach", c, c);
            MMI_OP2Z("ppacb", c, c);
            MIPS_ASM_SW(c, 4, dst);
            VU0_SQC2(28, 0x10, w);
            {
                u32 a0p = md;
                rv = _acd_func_002CD590(a0p, th);
            }
        }
        t += dt;
        {
            register s32 i __asm__("$5");
            register s32 nn __asm__("$6");
            register float f2 __asm__("$f2");
            float f0;
            register float f1 __asm__("$f1");
            register float f3t __asm__("$f3");
            s32 sh;
            u32 e;
            register s32 lt __asm__("$4");
            i = ACD_V(s32, sp.i);
            pkt = rv;
            i += 1;
            sp.i = i;
            ACD_SEQ();
            f2 = *(float *)(sub + 0x38);
            f0 = *(float *)(w + 0);
            MIPS_CVT_W_S(f3t, f2);
            MIPS_MFC1(sh, f3t);
            f1 = *(float *)(w + 4);
            e = *(u32 *)(w + 8);
            f0 -= f1;
            ACD_SEQ();
            nn = ACD_V(s32, sp.n);
            sh <<= 1;
            e -= sh;
            lt = i < nn;
            ACD_SEQ();
            *(u32 *)(w + 8) = e;
            *(float *)(w + 0) = f0;
            if (lt) {
                goto next;
            }
        }
        goto done;
    other_path:
        {
            register u32 j __asm__("$2") = sp.j;
            u32 j1;
            register u32 lim __asm__("$2");
            idx = a0;
            j1 = j + 1;
            lim = *(u16 *)(res + 8);
            ACD_SEQ();
            j1 &= 0xFFFF;
            sp.j = j1;
            if (j1 < lim) {
                goto skip;
            }
        }
    }
done:
    {
        register s32 f __asm__("$2") = *(u16 *)(sub + 0xC0) & 0x4000;
        *(u16 *)(sub + 0xC0) = f;
        if (f == 0) {
            *(u32 *)(sub + 0xE4) += 0x200;
        }
    }
    {
        register u8 *bb __asm__("$3") = ACD_V(u8 *, sp.b);
        *(u8 **)(bb + 0x54) = pkt;
    }
}


extern u8 _yod_drawoff[] __asm__("owu_chr_drawoff_back");
void _yod_func_002B5880(void *dst, void *m, void *src) __asm__("func_002B5880");
void _yod_func_002B56D8(void *a, void *b, void *c) __asm__("func_002B56D8");
void _yod_func_002B5978(void *dst, void *src, float s) __asm__("func_002B5978");
void _yod_op_m_copy(void *a, void *b) __asm__("op_m_copy");
u8 *_yod_func_002CD590(u32 a, void *b) __asm__("func_002CD590");
u8 *_yod_opus_no_get(void *o, void *sub, s32 id) __asm__("opus_no_get");
float _yod_MsGetChrGround(s32 id) __asm__("MsGetChrGround");

/* DEBT(FAKE): values the original keeps in stack slots (spilled by its register allocator) and reloads at each use */
typedef struct {
    u8 *b;
    u8 *other;
    u8 *dst;
    u8 *pkt;
    void *l;
    s32 j;
    u8 *m40;
    s32 n;
    s32 s7;
} YodSpill;
/* DEBT(FAKE): volatile read of a spill slot (reload at this use) */
#define YOD_V(T, x) (*(T volatile *)&(x))
/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define YOD_SEQ() __asm__ volatile("")
/* DEBT(FAKE): empty asm statement that makes the compiler forget the spill-slot contents (forces the reload) */
#define YOD_MEM() __asm__ volatile("" : : : "memory")
/* DEBT(FAKE): assembler directives only (no instruction). The original asm blocks were written in noreorder mode:
 * no nop between an FPU compare and its branch (gas inserts one in reorder mode), and a `b` with the `vdiv` of the
 * other path in its delay slot, so the vdiv ALSO EXECUTES on the zero path, which the C does not say (harmless: Q
 * is not read there). That single vdiv is both the delay slot of `b` and the target of the `bnez`, which neither gas
 * in reorder mode nor gcc can produce; honest C that runs vdiv on both paths emits two vdivs and does not match
 * (LEV 11, same as func_002ACD20). Kept by user decision (2026-12-08). */
#define YOD_NOREORDER() __asm__ volatile(".set noreorder")
#define YOD_REORDER() __asm__ volatile(".set reorder")
/* DEBT(FAKE): one union type for the type-punned accesses the original does not disambiguate */
typedef union {
    s16 h;
    u8 *p;
} YodAny;

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for assembler delay-slot control, explicit nop padding. */
void opp_anm_yodare(u8 *th_, u8 *b_)
{
    YodSpill sp;
    /* DEBT(REG): long-lived values pinned to the registers of the original */
    register u8 *th __asm__("$17") = th_;
    u8 *sub;
    u8 *res;
    u8 *s3;
    u8 *base;
    u8 *m100;
    register u8 *w __asm__("$18");
    register s32 n0 __asm__("$20");
    register u8 *m2C0 __asm__("$20");
    u32 idx;
    s32 i; /* not pinned: $30 liveness is not tracked for explicit register variables */
    float lim;
    register float t __asm__("$f21");
    float dt;
    float f3;
    u32 a2;
    u32 a1;
    u8 *pB0;
    u8 *rv;
    float big;

    sub = *(u8 **)(th + 0x220);
    sp.b = b_;
    {
        register u32 m __asm__("$5") = sub[0xB3];
        register u32 ix __asm__("$3") = sub[0x18];
        register u8 *tb __asm__("$4");
        MIPS_LUI_HI(tb, owu_chr_drawoff_back);
        MIPS_ADDIU_LO(tb, tb, owu_chr_drawoff_back);
        if (*(u8 *)(ix + (u32)tb) & m) {
            return;
        }
    }
    YOD_MEM();
    {
        s32 id = *(s16 *)(sub + 0xA8);
        u8 *a1v;
        a1v = sub;
        sp.other = _yod_opus_no_get(sp.b, a1v, id);
    }
    {
        s32 h = *(s16 *)(sub + 0xAA);
        __asm__ volatile("" : "+r"(h));
        big = 10000.0f;
        __asm__ volatile("" : "+f"(big));
        lim = (float)h;
    }
    res = *(u8 **)(sub + 0xBC);
    if (big <= lim) {
        lim = 65536.0f;
    } else {
        float g = _yod_MsGetChrGround(sub[0x18]);
        float pr = lim * 0.0625f;
        lim = g + pr;
    }
    {
        u32 c = *(u16 *)(res + 4);
        register u8 *m40 __asm__("$3");
        register u8 *a0 __asm__("$4");
        register u8 *o __asm__("$6");
        u8 *o40;
        float f1;
        float f2;
        float f0;
        float f12;
        m40 = th + 0x40;
        sp.m40 = m40;
        YOD_SEQ();
        a0 = m40;
        YOD_SEQ();
        f1 = (float)(s32)c;
        f2 = 0.0625f;
        f0 = *(float *)(sub + 0x4C);
        YOD_SEQ();
        c <<= 5;
        o = YOD_V(u8 *, sp.other);
        s3 = res + c;
        __asm__ volatile("" : "+r"(s3));
        f0 /= f1;
        f12 = 0.00390625f;
        idx = *(u16 *)(res + 6);
        YOD_SEQ();
        o40 = o + 0x40;
        YOD_SEQ();
        base = res + 0x10;
        t = 0.0f;
        __asm__ volatile("" : "+f"(t));
        dt = f0 * f2;
        _yod_func_002B5978(a0, o40, f12);
    }
    *(u32 *)(th + 0x50) = 0;
    YOD_SEQ();
    a2 = *(u16 *)(res + 4);
    {
        register u32 r __asm__("$2");
        register u32 ro __asm__("$5");
        register u8 *pp __asm__("$3");
        r = idx % a2;
        __asm__("" : "+r"(r)); /* DEBT(REG): non-volatile empty asm, keeps the value in its pinned register */
        ro = r << 4;
        pp = base + ro;
        __asm__("" : "+r"(pp));
        *(u_long128 *)s3 = *(u_long128 *)pp;
    }
    YOD_MEM();
    {
        float y = *(float *)(s3 + 4);
        *(float *)(s3 + 0xC) = t;
        if (lim <= y) {
            *(float *)(s3 + 4) = lim;
            YOD_SEQ();
            *(u32 *)(th + 0x50) += 1;
            YOD_SEQ();
            a2 = *(u16 *)(res + 4);
        }
    }
    YOD_MEM();
    i = 1;
    s3 -= 0x10;
    t = dt + t;
    if (i < (s32)a2) {
        {
            u8 *o = YOD_V(u8 *, sp.other);
            pB0 = sub + 0xB0;
            a1 = *(u16 *)(res + 4);
            f3 = *(float *)(o + 0x30);
        }
        do {
            u32 v;
            register float f12 __asm__("$f12");
            VU0_LQC2(16, 0x10, s3);
            VU0_LQC2(17, 0, s3);
            VU0_LQC2(18, 0x40, th);
            VU0_OP("vadd.xyzw $vf31, $vf17, $vf18");
            VU0_OP("vsub.xyzw $vf31, $vf31, $vf16");
            VU0_OP("vmul.xyz $vf30, $vf31, $vf31");
            VU0_OP("vaddy.x $vf30, $vf30, $vf30y");
            VU0_OP("vaddz.x $vf30, $vf30, $vf30z");
            VU0_OP("vsqrt Q, $vf30x");
            VU0_OP("vwaitq");
            VU0_OP("vaddq.x $vf30, $vf0, Q");
            VU0_OP("vdiv Q, $vf0w, $vf30x");
            VU0_OP("vwaitq");
            VU0_OP("vmulq.xyz $vf29, $vf31, Q");
            MIPS_MFC1(v, dt);
            VU0_QMTC2_NI(31, v);
            VU0_OP("vmulx.xyz $vf29, $vf29, $vf31x");
            VU0_OP("vadd.xyz $vf29, $vf29, $vf16");
            VU0_SQC2(29, 0, s3);
            MIPS_ASM_SWC1(t, 0xC, s3);
            MIPS_ASM_LWC1(f12, 4, s3);
            YOD_NOREORDER();
            if (!(lim <= f12)) {
                goto no_hit;
            }
            MIPS_NOP();
            YOD_REORDER();
            MIPS_ASM_SWC1(lim, 4, s3);
            MIPS_ASM_LWU(v, 0x50, th);
            MIPS_ASM_ADDIU(v, 0x1);
            MIPS_ASM_SW(v, 0x50, th);
        no_hit:
            MIPS_ASM_ADDIU(i, 0x1);
            t += dt;
            MIPS_ASM_ADDIU(s3, -0x10);
        } while (i < (s32)a2);
    } else {
        register u8 *o __asm__("$3") = YOD_V(u8 *, sp.other);
        pB0 = sub + 0xB0;
        a1 = *(u16 *)(res + 4);
        f3 = *(float *)(o + 0x30);
    }
    {
        u32 v;
        register s32 fl __asm__("$3");
        MIPS_ASM_LW(v, 0x50, th);
        if (v != a1) {
            goto no_flag;
        }
        MIPS_ASM_LH(fl, 0, pB0);
        MIPS_ASM_ORI(fl, 0x1);
        MIPS_ASM_SH(fl, 0, pB0);
    no_flag:
    }
    {
        s32 c1;
        register s32 c0 __asm__("$4");
        c1 = (s32)f3;
        if (c1 <= 0) {
            return;
        }
        c0 = (s32)*(float *)(sp.other + 0x4C);
        {
            s32 nv = c1 - c0;
            sp.n = nv;
            n0 = nv;
            if (nv <= 0) {
                return;
            }
        }
        {
            u8 *o;
            u32 x;
            float k;
            register float f0 __asm__("$f0");
            float zero;
            register float lim2 __asm__("$f20");
            register float tt __asm__("$f21");
            register u8 *o2 __asm__("$6");
            float fa;
            float f1;
            u32 e4;

            o = YOD_V(u8 *, sp.other);
            YOD_SEQ();
            x = a2 << 4;
            k = 0.0625f;
            __asm__ volatile("" : "+f"(k));
            s3 = base + x;
            f0 = *(float *)(o + 0x34);
            w = th + 0x140;
            zero = 0.0f;
            __asm__ volatile("" : "+f"(zero));
            f0 /= f3;
            lim2 = *(float *)(s3 + 0xC);
            dt = f0 * k;
            tt = dt * f3;
            if (zero < dt) {
                if (lim2 < tt) {
                    dt = lim2 / f3;
                }
            } else {
                dt = zero;
            }
            o2 = sp.other;
            fa = (float)c0;
            f1 = *(float *)(sub + 0x3C);
            f0 = *(float *)(o2 + 0x3C);
            e4 = *(u32 *)(sub + 0xE4);
            f1 -= f0;
            *(u32 *)(w + 8) = e4;
            f1 /= f3;
            *(float *)(w + 4) = f1;
            f1 *= fa;
            f0 = *(float *)(sub + 0x3C);
            f0 -= f1;
            *(float *)(w + 0) = f0;
            {
                u32 q0;
                register u32 q1 __asm__("$3");
                YOD_SEQ();
                q0 = *(u32 *)(sub + 0xC8);
                q1 = *(u32 *)(o2 + 0xC8);
                *(u32 *)(w + 0x10) = q0;
                MMI_OP2Z("pextlb", q0, q0);
                MMI_OP2Z("pextlh", q0, q0);
                MMI_OP2Z("pextlb", q1, q1);
                MMI_OP2Z("pextlh", q1, q1);
                VU0_QMTC2_NI(29, c1);
                VU0_QMTC2_NI(30, q1);
                VU0_QMTC2_NI(31, q0);
                VU0_OP("vitof0.xyzw $vf29, $vf29");
                VU0_OP("vitof0.xyzw $vf30, $vf30");
                VU0_OP("vitof0.xyzw $vf31, $vf31");
                VU0_OP("vdiv Q, $vf0w, $vf29x");
                VU0_OP("vsub.xyzw $vf28, $vf30, $vf31");
                VU0_QMTC2_NI(27, c0);
                VU0_OP("vitof0.xyzw $vf27, $vf27");
                VU0_OP("vwaitq");
                VU0_OP("vmulq.xyzw $vf28, $vf28, Q");
                VU0_SQC2(28, 0x20, w);
                VU0_OP("vmulx.xyzw $vf28, $vf28, $vf27x");
                VU0_OP("vadd.xyzw $vf31, $vf31, $vf28");
                VU0_SQC2(31, 0x10, w);
            }
        }
    }
    sp.dst = th;
    t = 0.0f;
    {
        void *l;
        u32 c80;
        u8 *m80;
        u32 c4;
        register u32 x __asm__("$2");
        register u8 *bb __asm__("$2");
        register u8 *pk __asm__("$2");
        l = opus_local_get((ScriptThread *)th, (ScriptSub *)sub);
        i = 0;
        sp.l = l;
        YOD_SEQ();
        {
            u8 *m40 = YOD_V(u8 *, sp.m40);
            sp.j = 0;
            _yod_op_m_copy(m40, l);
        }
        c80 = 0x80;
        th[0x18] = 0;
        *(u16 *)(th + 2) = c80;
        m80 = th + 0x80;
        __asm__ volatile("" : "+r"(m80));
        *(u8 **)(th + 0x10) = m80;
        YOD_SEQ();
        c4 = *(u16 *)(res + 4);
        *(u32 *)(th + 8) = 0;
        a2 = c4 & 0xFFFF;
        *(u32 *)(th + 0xC) = 0;
        x = a2 << 4;
        c4 -= 1;
        s3 = base + x;
        idx = c4 & 0xFFFF;
        bb = YOD_V(u8 *, sp.b);
        pk = *(u8 **)(bb + 0x54);
        sp.pkt = pk;
    }
    if (n0 > 0) {
        u32 a0;
        register u8 *q __asm__("$7");

        {
            register s32 s7i __asm__("$3") = idx - 1;
            sp.s7 = s7i;
        }
        goto top;
        /* DEBT(FAKE): an empty loop construct in front of the label gives it the 8-byte loop alignment of the
         * original (which was a real loop statement) */
        do {
        } while (0);
        for (;;) {
        next:
            a2 = *(u16 *)(res + 4);
            goto top;
        skip:
            a0 -= 1;
            sp.s7 = a0;
        top:
            {
                u32 sv = YOD_V(s32, sp.s7);
                register u32 r __asm__("$2");
                a0 = sv & 0xFFFF;
                r = a0 % a2;
                r <<= 4;
                q = s3 + r;
            }
            lim = *(float *)(q + 0xC);
            if (!(t <= lim)) {
                goto other_path;
            }
            {
                u32 kk;
                register u32 r __asm__("$3");
                register u32 ro __asm__("$5");
                register u8 *p __asm__("$3");
                long z;
                kk = 0x70003F00;
                r = idx % a2;
                __asm__("" : "+r"(r)); /* DEBT(REG) */
                ro = r << 4;
                p = s3 + ro;
                VU0_LQC2_IN3(31, 0, p, q, kk);
                VU0_LQC2(30, 0, q);
                MIPS_MFC1(z, t);
                VU0_QMTC2_NI(28, z);
                VU0_OP("vsub.xyz $vf26, $vf30, $vf31");
                VU0_OP("vmul.xyz $vf29, $vf26, $vf26");
                VU0_OP("vaddy.x $vf29, $vf29, $vf29y");
                VU0_OP("vaddz.x $vf29, $vf29, $vf29z");
                VU0_OP("vsqrt Q, $vf29x");
                VU0_OP("vsubw.x $vf27, $vf28, $vf31w");
                VU0_OP("vwaitq");
                VU0_OP("vaddq.x $vf29, $vf0, Q");
                VU0_QMFC2_NI(z, 29);
                if ((s32)z != 0) {
                    goto nz;
                }
                VU0_OP("vmove.xyzw $vf26, $vf0");
                YOD_NOREORDER();
                goto join;
            nz:
                VU0_OP("vdiv Q, $vf27x, $vf29x");
                YOD_REORDER();
                VU0_OP("vwaitq");
                VU0_OP("vmulq.xyz $vf26, $vf26, Q");
            join:
                VU0_OP("vadd.xyz $vf26, $vf26, $vf31");
                VU0_SQC2(26, 0xF0, th);
                MIPS_NOP();
            }
            m100 = th + 0x100;
            m2C0 = th + 0x2C0;
            op_unit_m_scale(m100, *(float *)w * 0.000244140625f);
            _yod_func_002B5880(th + 0x130, YOD_V(void *, sp.l), th + 0xF0);
            {
                u8 *m80a = th;
                m80a += 0x80;
                _yod_func_002B56D8(m80a, m2C0, m100);
            }
            {
                u8 *a0m = m100;
                if (((YodAny *)(sub + 0xC6))->h != 0) {
                    register float k16 __asm__("$f0");
                    register float cv __asm__("$f20");
                    register u8 *a1m __asm__("$5");
                    register u8 *a2m __asm__("$6");
                    s32 h;
                    float f1v;
                    __asm__ volatile("" : "+r"(a0m));
                    ((YodAny *)(th + 0x1C))->p = m100;
                    k16 = 0.0625f;
                    __asm__ volatile("" : "+f"(k16));
                    a1m = m2C0;
                    YOD_SEQ();
                    h = ((YodAny *)(sub + 0xC6))->h;
                    a2m = a0m;
                    __asm__ volatile("" : "+r"(a2m));
                    f1v = *(float *)(th + 0x138);
                    __asm__ volatile("" : "+f"(f1v));
                    cv = (float)h;
                    *(float *)(th + 0x138) = f1v + cv * k16;
                    _yod_func_002B56D8(a0m, a1m, a2m);
                } else {
                    *(u8 **)(th + 0x1C) = 0;
                }
            }
            *(u8 **)(th + 0x14) = sp.pkt;
            YOD_SEQ();
            {
                u32 md;
                register u8 *dst __asm__("$4");
                u32 c;
                {
                    u32 fr = *(u32 *)(w + 8);
                    u32 dv = *(u16 *)(sub + 0xE8);
                    register u32 *tbl __asm__("$3");
                    u32 r;
                    fr >>= 8;
                    r = fr % dv;
                    tbl = *(u32 **)(sub + 0xE0);
                    md = *(u32 *)((r << 2) + (u32)tbl);
                }
                YOD_SEQ();
                dst = YOD_V(u8 *, sp.dst);
                VU0_LQC2_OFF_IN3(31, 0x10, 0, w, dst, md);
                VU0_LQC2(30, 0x20, w);
                VU0_OP("vftoi0.xyzw $vf29, $vf31");
                VU0_OP("vadd.xyzw $vf28, $vf31, $vf30");
                VU0_QMFC2_NI(c, 29);
                MMI_OP2Z("ppach", c, c);
                MMI_OP2Z("ppacb", c, c);
                MIPS_ASM_SW(c, 4, dst);
                VU0_SQC2(28, 0x10, w);
                {
                    u32 a0p = md;
                    rv = _yod_func_002CD590(a0p, th);
                }
            }
            i += 1;
            {
                register u8 *o __asm__("$6");
                register float f2 __asm__("$f2");
                float f0;
                float f1;
                register float f3t __asm__("$f3");
                s32 sh;
                register s32 nn __asm__("$2");
                u32 e;
                register s32 lt __asm__("$4");
                register s32 sh2 __asm__("$2");
                o = YOD_V(u8 *, sp.other);
                t += dt;
                f2 = *(float *)(o + 0x38);
                YOD_SEQ();
                sp.pkt = rv;
                MIPS_CVT_W_S(f3t, f2);
                MIPS_MFC1(sh, f3t);
                nn = YOD_V(s32, sp.n);
                f0 = *(float *)(w + 0);
                f1 = *(float *)(w + 4);
                lt = i < nn;
                e = *(u32 *)(w + 8);
                sh2 = sh << 1;
                f0 -= f1;
                e -= sh2;
                *(u32 *)(w + 8) = e;
                *(float *)(w + 0) = f0;
                if (lt) {
                    goto next;
                }
            }
            goto done;
        other_path:
            {
                register u32 j __asm__("$2") = sp.j;
                u32 j1;
                register u32 lm __asm__("$2");
                idx = a0;
                j1 = j + 1;
                lm = *(u16 *)(res + 8);
                YOD_SEQ();
                j1 &= 0xFFFF;
                sp.j = j1;
                if (j1 < lm) {
                    goto skip;
                }
            }
            break;
        }
    }
done:
    {
        register s32 f __asm__("$2") = *(u16 *)(sub + 0xC0) & 0x4000;
        *(u16 *)(sub + 0xC0) = f;
        if (f == 0) {
            u8 *o = YOD_V(u8 *, sp.other);
            *(u32 *)(o + 0xE4) += 0x200;
        }
    }
    {
        register u8 *pk __asm__("$6") = YOD_V(u8 *, sp.pkt);
        register u8 *bb __asm__("$4") = YOD_V(u8 *, sp.b);
        *(u8 **)(bb + 0x54) = pk;
    }
}


int func_002B2F30(int, int, u8, u8);

void func_002AD890(AnimCtx *o, void *b)
{
    register u8 *t __asm__("$3") = (u8 *)o->p220; /* DEBT(REG): t in $3 holds the source vector address. */
    register unsigned int limit __asm__("$2"); /* DEBT(REG): limit in $2 holds the limit transferred to the vector-unit control register. */
    register int rgba __asm__("$6"); /* DEBT(REG): rgba in $6 holds the packed color returned by the vector calculation. */

    VU0_LQC2(31, 0x40, t);
    limit = 0x437f0000;
    VU0_CTC2_NI(21, limit);
    VU0_OP("vsub.xyzw $vf30, $vf0, $vf0");
    VU0_OP("vminii.xyzw $vf31, $vf31, I");
    VU0_OP("vmax.xyzw $vf31, $vf31, $vf30");
    VU0_OP("vftoi0.xyzw $vf31, $vf31");
    VU0_QMFC2_NI(rgba, 31);
    __asm__ volatile("ppach %0, $0, %0" : "+r"(rgba));
    __asm__ volatile("ppacb %0, $0, %0" : "+r"(rgba));
    *(int *)((u8 *)b + 0x54) = func_002B2F30(*(int *)((u8 *)b + 0x54), rgba, t[0xA8], t[0xA9]);
}

extern u8 _dtt_drawoff[] __asm__("owu_chr_drawoff_back");
extern u8 _dtt_gsenv[] __asm__("D_006F2CE0");
void _dtt_func_002B5880(void *dst, void *m, void *src) __asm__("func_002B5880");
void _dtt_op_unit_m(void *m) __asm__("op_unit_m");
void _dtt_func_002B52C0(void *a, void *b, void *c) __asm__("func_002B52C0");
void _dtt_func_002830A0(void *a) __asm__("func_002830A0");
int _dtt_func_002832F0(void *a) __asm__("func_002832F0");
void _dtt_func_002B2AD8(void *p, s32 n, s32 a, s32 b) __asm__("func_002B2AD8");

/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define DTT_SEQ() __asm__ volatile("")

void opp_dtt(u8 *th, u8 *b)
{
    u8 *sub = *(u8 **)(th + 0x220);
    u16 *tp;
    u8 *g;
    u8 *w;
    u8 *m80;
    u8 *m40;
    u8 *pkt;
    float one;
    float k;
    float fx, fy;
    s32 fl;
    register u32 c __asm__("$2");
    u_long128 q;

    if (_dtt_drawoff[sub[0x18]] & sub[0xB3]) {
        return;
    }
    tp = *(u16 **)(sub + 0xA8);
    g = _dtt_gsenv;
    w = th + 0x100;
    MMI_SQ_ZERO(0, w);
    one = 1.0f;
    {
        /* DEBT(REG)/DEBT(ORDER): both operands of the original asm block are prepared before the store */
        register u8 *dst __asm__("$5") = th + 0x110;
        register u8 *src __asm__("$4") = sub + 0xC8;
        *(float *)(w + 0xC) = one;
        MIPS_ASM_LW(c, 0, src);
        MMI_OP2Z("pextlb", c, c);
        MMI_OP2Z("pextlh", c, c);
        VU0_QMTC2_NI(31, c);
        VU0_OP("vitof0.xyzw $vf31, $vf31");
        VU0_SQC2(31, 0, dst);
    }
    k = 0.0625f;
    m80 = th + 0x80;
    op_unit_m_scale(m80, k);
    *(u_long128 *)(th + 0x40) = *(u_long128 *)(sub + 0x90);
    DTT_SEQ();
    {
        void *l = opus_local_get((ScriptThread *)th, (ScriptSub *)sub);
        m40 = th + 0x40;
        _dtt_func_002B5880(th + 0xB0, l, m40);
    }
    q = *(u_long128 *)(th + 0xB0);
    *(float *)(w + 0xC) = one;
    *(u_long128 *)(th + 0x100) = q;
    _dtt_op_unit_m(th);
    _dtt_func_002B52C0(th, th, sub + 0x30);
    MMI_SQ_ZERO(0x40, th);
    *(float *)(th + 0x48) = *(float *)(sub + 0x4C) * k;
    _dtt_func_002B5880(m40, th, m40);
    MMI_SQ_ZERO(0xB0, th);
    _dtt_func_002B5880(th, m80, m40);
    {
        /* DEBT(REG)/DEBT(ORDER): this block follows the original instruction order with pinned temporaries */
        u8 *v0p;
        u64 v0q;
        register u32 v1 __asm__("$3");
        float f0;
        register float f1 __asm__("$f1");
        register float f2 __asm__("$f2");
        register float f3 __asm__("$f3");
        register float f4 __asm__("$f4");

        v0p = th + 0x2C0;
        v1 = tp[1];
        *(u8 **)(w + 0x28) = v0p;
        DTT_SEQ();
        *(u8 **)(w + 0x20) = v0p;
        DTT_SEQ();
        f2 = (float)(s32)v1;
        f4 = 0.00390625f;
        f0 = *(float *)(th + 0);
        f2 *= k;
        DTT_SEQ();
        v1 = tp[2];
        *(float *)(w + 0x30) = f0;
        f1 = (float)(s32)v1;
        DTT_SEQ();
        v0q = *(u64 *)(g + 0x20);
        f0 = *(float *)(th + 4);
        v0q &= 0x1FF;
        v1 = tp[0];
        *(float *)(w + 0x34) = f0;
        DTT_SEQ();
        f1 *= k;
        fl = (s32)v0q;
        __asm__ volatile("" : "+r"(fl));
        f3 = *(float *)(th + 8);
        *(u32 *)(w + 0x3C) = 0;
        *(float *)(w + 0x38) = f3;
        f0 = *(float *)(sub + 0x3C);
        f2 *= f0;
        f2 *= f4;
        *(float *)(w + 0x58) = f2;
        f0 = *(float *)(sub + 0x3C);
        f1 *= f0;
        f1 *= f4;
        *(float *)(w + 0x5C) = f1;
        if (v1 != 0) {
            if (fl == 0) {
                fl = 0xD00;
            } else {
                fl = 0;
            }
        } else {
            if (fl != 0) {
                fl = 0xD00;
            }
        }
    }
    {
        u64 bits = 0x24020000;
        u64 hi = 0x200000000ULL;
        bits = fl | bits;
        pkt = *(u8 **)(b + 0x54);
        {
            u8 *wa = w;
            u8 *e;
            u64 q50;
            u64 q40;
            __asm__ volatile("" : "+r"(wa));
            bits |= hi;
            e = pkt + 0x10;
            *(u64 *)(w + 0x40) = bits;
            *(u8 **)(w + 0x24) = e;
            q50 = *(u64 *)(g + 0x50);
            *(u64 *)(w + 0x48) = q50;
            q40 = *(u64 *)(g + 0x40);
            *(u64 *)(w + 0x50) = q40;
            _dtt_func_002830A0(wa);
        }
    }
    if (_dtt_func_002832F0(w)) {
        u8 *e = *(u8 **)(w + 0x24);
        *(u8 **)(b + 0x54) = e;
        _dtt_func_002B2AD8(pkt, (s32)(e - pkt) >> 4, *(s32 *)(w + 0x2C) / 0x3000, 0);
    }
}


extern u8 _amm_drawoff[] __asm__("owu_chr_drawoff_back");
extern u8 *(*_amm_D_00373728[])(u8 *, u8 *, u8 *, u8 *) __asm__("D_00373728");
extern float _amm_sin[] __asm__("eff_sin_t");
extern u8 *_amm_chr_hd[] __asm__("owu_chr_hd");
void _amm_func_002B5880(void *dst, void *m, void *src) __asm__("func_002B5880");
void _amm_func_002B56D8(void *a, void *b, void *c) __asm__("func_002B56D8");
void _amm_func_002B5978(void *dst, void *src, float s) __asm__("func_002B5978");
void _amm_op_m_copy(void *a, void *b) __asm__("op_m_copy");
u8 *_amm_func_002CD590(u8 *a, void *b) __asm__("func_002CD590");
s32 _amm_func_00107428(void *chr, s32 bone, void *in, void *out) __asm__("func_00107428");
float _amm_func_00110AF0(void *chr) __asm__("func_00110AF0");
void _amm_opus_chara_root_m_get(void *m, void *chr) __asm__("opus_chara_root_m_get");
void _amm_opus_get_bone_matrix(void *m, void *chr, s32 bone) __asm__("opus_get_bone_matrix");

/* DEBT(FAKE): values the original keeps in stack slots (spilled by its register allocator) and reloads at each use */
typedef struct {
    u8 *b;
    u8 *pkt;
    s32 n;
} AmmSpill;
#define AMM_V(T, x) (*(T volatile *)&(x))
/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define AMM_SEQ() __asm__ volatile("")
/* DEBT(FAKE): empty asm statement that makes the compiler forget memory contents (forces a reload) */
#define AMM_MEM() __asm__ volatile("" : : : "memory")

void opp_anmm(u8 *th_, u8 *b_)
{
    AmmSpill sp;
    /* DEBT(REG): long-lived values pinned to the registers of the original */
    u8 *th = th_;
    register u8 *hd __asm__("$22");
    u8 *e;
    u8 *r;
    u8 *next; /* not pinned: $30 liveness is not tracked for explicit register variables */
    u8 *m100;
    u8 *mC0;
    u8 *m140;
    u8 *chr;
    s32 n;
    u32 cnt;
    u8 *pc;
    register float *sin3 __asm__("$11");

    /* DEBT(ORDER): two empty statements (no instruction): the first "sets" e at function entry and the second lists
     * it as an input. This gives the prologue's save of $s4 the same scheduling priority as the save of $s5 and so
     * the original order (sd s5, sd s4, move s5,a0, ...).
     * DEBT(REG): the second one also keeps the argument copy in the pinned register. */
    __asm__("" : "=r"(e));
    __asm__ volatile("" : "+r"(th) : "r"(e));
    sp.b = b_;
    {
        u8 *sub = *(u8 **)(th + 0x220);
        hd = *(u8 **)(sub + 0xA8);
        th[0x210] = 0;
        e = hd + 0x20;
        {
            /* DEBT(ORDER): pinned argument, set before the other one as in the original */
            void *lm = opus_local_get((ScriptThread *)th_, (ScriptSub *)sub);
            __asm__ volatile("" : "+r"(lm));
            _amm_op_m_copy(th + 0x40, lm);
        }
    }
    {
        u32 c80;
        u8 *m80;
        register u32 h4 __asm__("$2");
        register u8 *bb __asm__("$2");
        register u8 *pk __asm__("$2");
        *(u32 *)(th + 8) = 0;
        AMM_SEQ();
        c80 = 0x80;
        *(u16 *)(th + 2) = c80;
        AMM_SEQ();
        m80 = th + 0x80;
        h4 = *(u32 *)(hd + 4);
        n = 0;
        __asm__ volatile("" : "+r"(n));
        th[0x18] = 0;
        *(u8 **)(th + 0x1C) = m80;
        AMM_SEQ();
        *(u8 **)(th + 0x10) = m80;
        *(u32 *)(th + 0xC) = h4;
        bb = AMM_V(u8 *, sp.b);
        cnt = *(u16 *)(hd + 0);
        pk = *(u8 **)(bb + 0x54);
        sp.pkt = pk;
    }
    if (cnt == 0) {
        goto out;
    }
    /* DEBT(FAKE): an empty loop construct in front of the label gives it the 8-byte loop alignment of the original */
    do {
    } while (0);
top:
    pc = *(u8 **)(e + 0);
    {
        register u8 *bb __asm__("$3") = sp.b;
        if (pc == 0) {
            goto empty;
        }
        {
            u32 h = *(u16 *)(e + 0x4C);
            u8 *o;
            s32 f212;
            o = *(u8 **)(bb + 0x20);
            h <<= 8;
            f212 = *(s16 *)(th + 0x212);
            r = o + h;
            if (f212 != 0) {
                u32 c = *(u32 *)(e + 0x1C);
                *(u32 *)(th + 4) = c;
                VU0_LQC2(16, 0x10, e);
                n += 1;
                next = e + 0x50;
                sp.n = n;
                goto dispatch;
            }
        }
    }
    {
        register u32 c __asm__("$2") = e[9];
        register u32 c8 __asm__("$3");
        c -= 1;
        c8 = c & 0xFF;
        e[9] = c;
        if (c8 == 0) {
            /* DEBT(REG): the `lui` half of the callback table address, kept in $s0 across the loop as in the original */
            u8 *tblhi;
            n += 1;
            MIPS_LUI_HI(tblhi, D_00373728);
            sp.n = n;
            next = e + 0x50;
        again:
            {
                u32 op = *(u16 *)pc;
                register u8 *tbl __asm__("$7");
                u8 *slot;
                u8 *bb;
                u8 *a0v;
                MIPS_ADDIU_LO(tbl, tblhi, D_00373728);
                a0v = th;
                __asm__ volatile("" : "+r"(a0v));
                slot = (u8 *)(op & 0xFF);
                AMM_SEQ();
                *(u16 *)(th + 0x21A) = op;
                AMM_SEQ();
                slot = (u8 *)((u32)slot << 2);
                slot += (u32)tbl;
                __asm__ volatile("" : "+r"(slot));
                bb = AMM_V(u8 *, sp.b);
                pc = (*(u8 *(**)(u8 *, u8 *, u8 *, u8 *))slot)(a0v, bb, pc, e);
            }
            {
                u32 fl = th[0x210];
                if (fl == 0) {
                    goto again;
                }
                e[9] = fl;
                *(u8 **)(e + 0) = pc;
                th[0x210] = 0;
                if (pc == 0) {
                    goto cont_reload;
                }
            }
        } else {
            n += 1;
            next = e + 0x50;
            sp.n = n;
        }
    }
    {
        s32 h0;
        s32 h1;
        register u32 w0 __asm__("$4");
        u32 w1;
        register s32 g0 __asm__("$6");
        register s32 g1 __asm__("$7");
        VU0_LQC2(16, 0x10, e);
        VU0_LQC2(17, 0x20, e);
        VU0_LQC2(18, 0x30, e);
        MIPS_ASM_LH(h0, 0xC, e);
        MIPS_ASM_LH(h1, 0xE, e);
        MIPS_ASM_LWU(w0, 0x1C, e);
        MIPS_ASM_LWU(w1, 0x2C, e);
        MIPS_ASM_LH(g0, 0x3C, e);
        MIPS_ASM_LH(g1, 0x3E, e);
        VU0_OP("vadd.xyzw $vf17, $vf17, $vf18");
        VU0_OP("vadd.xyzw $vf16, $vf16, $vf17");
        MIPS_ADD(h0, h0, h1);
        MMI_OP3V("paddb", w0, w0, w1);
        MIPS_ADD(g0, g0, g1);
        VU0_SQC2(17, 0x20, e);
        VU0_SQC2(16, 0x10, e);
        MIPS_ASM_SH(h0, 0xC, e);
        MIPS_ASM_SW(w0, 0x1C, e);
        MIPS_ASM_SW(w0, 0x4, th);
        MIPS_ASM_SW(w1, 0x2C, e);
        MIPS_ASM_SH(g0, 0x3C, e);
    }
dispatch:
    switch (e[0x4E]) {
    case 0:
        {
            u32 k = 0x3D800000;
            VU0_QMTC2_NI(31, k);
            VU0_OP("vmulx.xyzw $vf16, $vf16, $vf31x");
        }
        sin3 = _amm_sin;
        break;
    case 2:
        {
            register u32 a __asm__("$3");
            u32 k;
            float *tb;
            register u32 ix __asm__("$2");
            register float f0 __asm__("$f0");
            float f1;
            MIPS_ASM_LW(a, 0x18, e);
            VU0_QMTC2_NI(31, a);
            VU0_OP("vftoi0.xyzw $vf31, $vf31");
            VU0_QMFC2_NI(a, 31);
            tb = _amm_sin;
            /* DEBT(FAKE): hides the table address so that only its `lui` half is shared with the reload below */
            __asm__("" : "+r"(tb));
            a &= 0xFFF;
            ix = a << 2;
            f0 = *(float *)(e + 0x10);
            ix += (u32)tb;
            a += 0x400;
            f1 = *(float *)ix;
            AMM_SEQ();
            a &= 0xFFF;
            ix = a << 2;
            AMM_SEQ();
            f0 = f1 * f0;
            ix += (u32)tb;
            *(float *)(th + 0xC0) = f0;
            f1 = *(float *)ix;
            AMM_SEQ();
            f0 = *(float *)(e + 0x10);
            f0 = f1 * f0;
            *(float *)(th + 0xC8) = f0;
            f1 = *(float *)(e + 0x14);
            *(float *)(th + 0xC4) = f1;
            AMM_SEQ();
            k = 0x3D800000;
            VU0_QMTC2_NI(31, k);
            VU0_LQC2(16, 0xC0, th);
            VU0_LQC2(30, 0x40, e);
            VU0_OP("vadd.xyz $vf16, $vf16, $vf30");
            VU0_OP("vmulx.xyzw $vf16, $vf16, $vf31x");
        }
        sin3 = _amm_sin;
        break;
    case 3:
        {
            register u32 a __asm__("$3");
            u32 k;
            float *tb;
            register u32 ix __asm__("$2");
            register float f0 __asm__("$f0");
            float f1;
            MIPS_ASM_LW(a, 0x18, e);
            VU0_QMTC2_NI(31, a);
            VU0_OP("vftoi0.xyzw $vf31, $vf31");
            VU0_QMFC2_NI(a, 31);
            tb = _amm_sin;
            /* DEBT(FAKE): hides the table address so that only its `lui` half is shared with the reload below */
            __asm__("" : "+r"(tb));
            a &= 0xFFF;
            ix = a << 2;
            f0 = *(float *)(e + 0x10);
            ix += (u32)tb;
            a += 0x400;
            f1 = *(float *)ix;
            AMM_SEQ();
            a &= 0xFFF;
            ix = a << 2;
            AMM_SEQ();
            f0 = f1 * f0;
            ix += (u32)tb;
            *(float *)(th + 0xC0) = f0;
            f1 = *(float *)ix;
            AMM_SEQ();
            f0 = *(float *)(e + 0x10);
            f0 = f1 * f0;
            *(float *)(th + 0xC8) = f0;
            f1 = *(float *)(e + 0x14);
            *(float *)(th + 0xC4) = f1;
            AMM_SEQ();
            k = 0x3D800000;
            VU0_QMTC2_NI(31, k);
            VU0_LQC2(16, 0xC0, th);
            VU0_OP("vmulx.xyzw $vf16, $vf16, $vf31x");
        }
        sin3 = _amm_sin;
        break;
    case 4:
        chr = _amm_chr_hd[r[0x18]];
        _amm_func_00107428(chr, (s32)*(float *)(e + 0x40), 0, th + 0xC0);
        _amm_func_00107428(chr, (s32)*(float *)(e + 0x44), 0, th + 0xD0);
        {
            register u32 k7 __asm__("$8") = 0x70000000;
            register u32 k __asm__("$2") = 0x3D800000;
            __asm__ volatile("" : "+r"(k7));
            VU0_QMTC2_NI(27, k);
            VU0_OP("vmulx.xyzw $vf16, $vf16, $vf27x");
            VU0_LQC2(29, 0x40, e);
            VU0_LQC2(30, 0xC0, th);
            VU0_LQC2(31, 0xD0, th);
            VU0_OP("vsub.xyz $vf31, $vf31, $vf30");
            VU0_OP("vmulz.xyz $vf31, $vf31, $vf29z");
            VU0_OP("vadd.xyz $vf31, $vf31, $vf30");
            VU0_OP("vadd.xyz $vf16, $vf31, $vf16");
        }
        sin3 = _amm_sin;
        break;
    case 5:
        {
            register u32 ci __asm__("$8");
            float len;
            VU0_SQC2(16, 0xC0, th);
            ci = r[0x18];
            m100 = th + 0x100;
            m140 = th + 0x140;
            mC0 = th + 0xC0;
            chr = _amm_chr_hd[ci];
            len = _amm_func_00110AF0(chr);
            _amm_opus_chara_root_m_get(m100, chr);
            _amm_opus_get_bone_matrix(m140, chr, (s32)*(float *)(e + 0x40));
            _amm_func_002B56D8(m100, m100, m140);
            _amm_func_002B5978(mC0, mC0, 10.0f / len);
            _amm_func_002B5880(mC0, m100, mC0);
            VU0_LQC2(16, 0xC0, th);
        }
        sin3 = _amm_sin;
        break;
    default:
        sin3 = _amm_sin;
        break;
    }
    {
        u32 v0;
        u32 v1;
        register u32 a0 __asm__("$4");
        register u32 a1 __asm__("$5");
        register s32 a2 __asm__("$6");
        u32 a3;
        register u32 t0 __asm__("$8");
        register u32 t1 __asm__("$9");
        register long t2 __asm__("$10");
        register float f13 __asm__("$f13");
        register float f14 __asm__("$f14");
        MMI_OP3ZZ("paddw", v0);
        v0 = 0x3F800000;
        MMI_OP3_Z2("pextlw", v1, v0);
        MMI_OP2Z("pextlw", a0, v1);
        MMI_OP3_Z2("pextlw", a1, v1);
        MIPS_ADDI0(t2, -0x1);
        MIPS_ASM_DSRL32(t2, 0);
        MIPS_ASM_LH(a2, 0x3C, e);
        MIPS_ASM_DSLL(a2, 2);
        MIPS_ASM_ANDI(a2, 0x3FFC);
        MIPS_ADD(a3, a2, sin3);
        MIPS_ASM_LWU(a3, 0, a3);
        MIPS_ASM_MTC1_ZERO(f14);
        MIPS_ASM_MTC1(f13, a3);
        MIPS_ASM_FPU_OP3("sub.s", f13, f14, f13);
        MIPS_MFC1(t0, f13);
        MIPS_ASM_AND(t0, t0, t2);
        MIPS_ADDI(a2, 0x1000);
        MIPS_ASM_ANDI(a2, 0x3FFC);
        MIPS_ADD(t1, a2, sin3);
        MIPS_ASM_LWU(t1, 0, t1);
        MMI_OP3V("pextlw", v0, a3, t1);
        MMI_OP3V("pextlw", v1, t1, t0);
        MIPS_ASM_LH(a2, 0xC, e);
        a3 = 0x39800000;
        VU0_QMTC2_NI(26, a2);
        VU0_QMTC2_NI(27, a3);
        VU0_QMTC2_NI(20, v0);
        VU0_QMTC2_NI(21, v1);
        VU0_QMTC2_NI(22, a0);
        VU0_QMTC2_NI(23, a1);
        VU0_OP("vitof0.xyzw $vf26, $vf26");
        VU0_LQC2(28, 0x40, th);
        VU0_LQC2(29, 0x50, th);
        VU0_LQC2(30, 0x60, th);
        VU0_LQC2(31, 0x70, th);
        VU0_OP("vmulx.x $vf26, $vf26, $vf27x");
        VU0_LQC2(12, 0x2C0, th);
        VU0_LQC2(13, 0x2D0, th);
        VU0_LQC2(14, 0x2E0, th);
        VU0_LQC2(15, 0x2F0, th);
        VU0_OP("vmulx.xyzw $vf20, $vf20, $vf26x");
        VU0_OP("vmulx.xyzw $vf21, $vf21, $vf26x");
        VU0_OP("vmulx.xyzw $vf22, $vf22, $vf26x");
        VU0_OP("vmulax.xyzw ACC, $vf28, $vf16x");
        VU0_OP("vmadday.xyzw ACC, $vf29, $vf16y");
        VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf16z");
        VU0_OP("vmaddw.xyzw $vf23, $vf31, $vf0w");
        VU0_OP("vmulax.xyzw ACC, $vf12, $vf20x");
        VU0_OP("vmadday.xyzw ACC, $vf13, $vf20y");
        VU0_OP("vmaddaz.xyzw ACC, $vf14, $vf20z");
        VU0_OP("vmaddw.xyzw $vf20, $vf15, $vf20w");
        VU0_OP("vmulax.xyzw ACC, $vf12, $vf21x");
        VU0_OP("vmadday.xyzw ACC, $vf13, $vf21y");
        VU0_OP("vmaddaz.xyzw ACC, $vf14, $vf21z");
        VU0_OP("vmaddw.xyzw $vf21, $vf15, $vf21w");
        VU0_OP("vmulax.xyzw ACC, $vf12, $vf22x");
        VU0_OP("vmadday.xyzw ACC, $vf13, $vf22y");
        VU0_OP("vmaddaz.xyzw ACC, $vf14, $vf22z");
        VU0_OP("vmaddw.xyzw $vf22, $vf15, $vf22w");
        VU0_OP("vmulax.xyzw ACC, $vf12, $vf23x");
        VU0_OP("vmadday.xyzw ACC, $vf13, $vf23y");
        VU0_OP("vmaddaz.xyzw ACC, $vf14, $vf23z");
        VU0_OP("vmaddw.xyzw $vf23, $vf15, $vf23w");
        VU0_SQC2(20, 0x80, th);
        VU0_SQC2(21, 0x90, th);
        VU0_SQC2(22, 0xA0, th);
        VU0_SQC2(23, 0xB0, th);
    }
    {
        register s32 f212 __asm__("$12") = *(s16 *)(th + 0x212);
        u8 *an;
        register u8 *tha __asm__("$5");
        if (f212 == 0) {
            /* DEBT(FAKE): keeps the known-zero register from being reused as the constant 0 below */
            an = *(u8 **)(e + 4);
            if (an == 0) {
                goto cont_reload;
            }
            {
                /* DEBT(REG): temporaries pinned to the registers of the original */
                register u32 c __asm__("$2");
                u32 kb;
                u8 *q;
                register s32 t __asm__("$2");
                c = e[0xA];
                c -= 1;
                kb = c & 0xFF;
                e[0xA] = c;
                if (kb == 0) {
                    c = e[0xB];
                    c += 1;
                    e[0xB] = c;
                    AMM_SEQ();
                    kb = c & 0xFF;
                    t = *(s16 *)(an + 4);
                    t = (s32)kb < t;
                    if (t == 0) {
                        c = an[4];
                        c -= 1;
                        kb = c & 0xFF;
                        kb <<= 3;
                        q = (u8 *)(kb + (u32)an);
                        t = *(s8 *)(q + 0x14);
                        t &= 0x80;
                        if (t != 0) {
                            e[0xB] = 0;
                        zero:
                            kb = 0;
                        } else {
                            t = e[8];
                            t &= 0x80;
                            if (t != 0) {
                                e[0xB] = 0;
                                goto zero;
                            }
                            /* DEBT(FAKE): keeps the known-zero register from being reused as the constant 0 below */
                            __asm__ volatile("" : "+r"(t));
                            *(u8 **)(e + 0) = 0;
                            goto cont_reload;
                        }
                    }
                    q = (u8 *)(kb << 3);
                    q += (u32)an;
                    {
                        s32 d = *(s16 *)(q + 0x12);
                        e[0xA] = d / 512;
                    }
                }
            }
        }
        if (_amm_drawoff[r[0x18]] & r[0xB3]) {
            goto cont_reload;
        }
        an = *(u8 **)(e + 4);
        tha = th;
        if (an == 0) {
            goto cont_reload;
        }
        {
            u8 *a;
            u8 *pk;
            a = (u8 *)(s32) * (s16 *)(an + e[0xB] * 8 + 0x10);
            __asm__ volatile("" : "+r"(a));
            pk = AMM_V(u8 *, sp.pkt);
            a = (u8 *)((s32)a + (s32)an);
            *(u8 **)(th + 0x14) = pk;
            sp.pkt = _amm_func_002CD590(a, tha);
        }
        goto cont_reload;
    }
empty:
    n += 1;
    next = e + 0x50;
    sp.n = n;
    goto cont;
cont_reload:
    cnt = *(u16 *)(hd + 0);
cont:
    n = AMM_V(s32, sp.n);
    e = next;
    if (n < (s32)cnt) {
        goto top;
    }
out:
    {
        u8 *pk = AMM_V(u8 *, sp.pkt);
        u8 *bb;
        __asm__ volatile("" : "+r"(pk));
        bb = AMM_V(u8 *, sp.b);
        *(u8 **)(bb + 0x54) = pk;
    }
}



typedef struct {
    u8 pad0[0x10];
    s32 tbl_off;
} OppAnmBlk;

s32 func_002AE200(u8 *a) {
    a[0x210] = 0xFF; /* DEBT(CAST): record type unknown, raw byte offset */
    return 0;
}

u16 *func_002AE210(AnimCtx *o, int b, u16 *p)
{
    o->b210 = o->h21A >> 8;
    return p + 1;
}

char *func_002AE228(s32 a, s32 b, s16 *p) {
    return (char *)p + p[1]; /* DEBT(CAST): s16 table whose second entry is a byte offset */
}

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for scalar seed constant is emitted using a handwritten lui/ori pair. */
u8 *func_002AE238(AnimCtx *o, int b, u8 *p)
{
    register int v __asm__("$8") = o->h21A >> 8;
    register int out __asm__("$9");

    register u32 one __asm__("$3"); /* DEBT(REG): one in $3 holds the constants transferred to the VU random calculation. */
    register u32 seedOffset __asm__("$5"); /* DEBT(REG): seedOffset in $5 holds the constants transferred to the VU random calculation. */

    __asm__ volatile("qmtc2.ni %0, $vf30" : : "r"(v) : "$2", "$4");
    one = 0x3f800000;
    __asm__ volatile("lui %0, 0x3ff1\n\tori %0, %0, 0x9120" : "=r"(seedOffset));
    VU0_OP("vrnext.xyzw $vf31, R");
    VU0_OP("vitof0.x $vf30, $vf30");
    VU0_QMTC2_NI(29, one);
    VU0_QMTC2_NI(27, seedOffset);
    VU0_OP("vsub.x $vf31, $vf31, $vf29");
    VU0_OP("vsubx.w $vf25, $vf31, $vf27x");
    VU0_OP("vmul.x $vf30, $vf31, $vf30");
    VU0_OP("vftoi0.x $vf30, $vf30");
    VU0_QMFC2_NI(out, 30);
    VU0_OP("vrinit R, $vf25w");
    o->b210 = out;
    return p + 2;
}

OppCmd16 *opp_anmm_anm(AnimCtx *o, G4AnimRes *r, OppCmd16 *p, G4AnimWork *w)
{
    OppSubRec *sub = &((OppSubRec *)r->p20)[w->h4C];
    OppAnmBlk *blk = (OppAnmBlk *)r->p60[sub->blk_idx];

    w->w4 = ((int *)(blk->tbl_off + (s32)blk))[p->arg];
    w->w8 = 0xFF010000;
    *(u8 *)&w->w8 = sub->bB3;
    w->wC = 0x100;
    w->w1C = 0x80808080;
    w->w2C = 0;
    w->w3C = 0;
    return p + 1;
}

u8 *opp_anmm_f(AnimCtx *o, int b, u8 *p, AnimWork *w)
{
    if ((s16)o->h21A & 0xF000) {
    } else {
        w->b08 |= 0x80;
    }
    return p + 2;
}
