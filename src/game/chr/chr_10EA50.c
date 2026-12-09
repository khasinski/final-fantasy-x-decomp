/* tu_013 0x10ea50-0x110158: low; ~Sg (config/tu_map.tsv) */
#define func_0010EF98 _hdr_func_0010EF98
#define func_0010F060 _hdr_func_0010F060
#include "common.h"
#include "ffx/q0.h"
#include "ffx/r0.h"
#include "ffx/u0.h"
#include "ffx/v0.h"
#undef func_0010EF98
#undef func_0010F060

/* DEBT(TYPE): global type guessed from the access width only */
void func_0010EA50(s32 v)
{
    D_0057EB58 = v;
}

void func_0010EA60(s8 v)
{
    D_0057EB40 = v;
}

void func_0010EA70(s8 v)
{
    D_0057EB44 = v;
}

void func_0010EA80(s8 v)
{
    D_0057EB41 = v;
}

void func_0010EA90(u8 v)
{
    D_0057EB49 = v;
}

void func_0010EAA0(s8 a, s8 b, s8 c)
{
    D_0057EB46 = a;
    D_0057EB47 = b;
    D_0057EB48 = c;
}

void func_0010EAC0(s8 v)
{
    D_0057EB43 = v;
}

void func_0010EAD0(s8 v)
{
    D_0057EB45 = v;
}

void func_0010EAE0(s8 v)
{
    D_0057EB42 = v;
}

void func_0010EAF0(float v)
{
    D_0057EB4C = v;
}

void func_0010EB00(float v)
{
    D_0057EB50 = v;
}

void func_0010EB10(s8 a, s8 b, s8 c, s8 d)
{
    D_0057EB54 = a;
    D_0057EB55 = b;
    D_0057EB56 = c;
    D_0057EB57 = d;
}

s32 func_0010EB38(void)
{
    return (yiGetRenderStatus() >> 14) & 1;
}

void func_0010EB60(s32 v)
{
    D_0057EB7C = v;
}

void func_0010EB70(float v)
{
    D_0057EB8C = (s32)(v * 128.0f);
}

void func_0010EB90(float a, float b, float c)
{
    D_0057EB80 = a;
    D_0057EB84 = b;
    D_0057EB88 = c;
}

s32 *func_0010EBB0(void)
{
    return &D_0057EBA0;
}

void func_0010EBC0(void)
{
    D_00303714 = (D_00303714 + 1) & 1;
}

typedef union {
    u_long128 q;
    u64 d[2];
    u32 w[4];
    float f[4];
} QwPkt;

typedef union {
    u_long128 q;
    struct {
        u64 NLOOP : 15;
        u64 EOP   : 1;
        u64 pad16 : 16;
        u64 id    : 14;
        u64 PRE   : 1;
        u64 PRIM  : 11;
        u64 FLG   : 2;
        u64 NREG  : 4;
        u64 REGS0 : 4;
        u64 REGS1 : 4;
        u64 REGS2 : 4;
        u64 REGS3 : 4;
        u64 REGS4 : 4;
        u64 REGS5 : 4;
        u64 REGS6 : 4;
        u64 REGS7 : 4;
        u64 REGS8 : 4;
        u64 REGS9 : 4;
        u64 REGS10: 4;
        u64 REGS11: 4;
        u64 REGS12: 4;
        u64 REGS13: 4;
        u64 REGS14: 4;
        u64 REGS15: 4;
    } bf;
} GifTagBF;

extern u64 D_0057EB90[2];
void func_00173828(float *a, float *b, float *c);

void *func_0010EBD8(QwPkt *pkt)
{
    GifTagBF tag0;
    GifTagBF tag1;
    float f0, f1, f2;
    u8 *p;

    pkt->d[1] = 0;
    pkt->d[0] = 0x1000001A;
    pkt++;

    pkt->d[0] = 0;
    pkt->w[2] = 0x11000000;
    pkt->w[3] = 0x51000008;
    pkt++;

    pkt->d[0] = 0x1000000000008007ULL;
    pkt->d[1] = 0xE;
    pkt++;

    pkt->d[0] = 0x5000F;
    pkt->d[1] = 0x47;
    pkt++;

    pkt->d[0] = 0x0000008000000068ULL;
    pkt->d[1] = 0x42;
    pkt++;

    pkt->d[0] = 0;
    pkt->d[1] = 0x49;
    pkt++;

    pkt->d[0] = 5;
    pkt->d[1] = 0x14;
    pkt++;

    pkt->d[1] = 0x3F;
    pkt++;

    pkt->d[0] = 5;
    pkt->d[1] = 0x8;
    p = (u8 *)func_001176F0();
    pkt++;

    pkt->d[0] = *(u64 *)(p + 0x18);
    pkt->d[1] = 6;
    D_0057EB90[0] = 0x1000000000000001ULL;
    D_0057EB90[1] = (D_0057EB44 != 0) ? 0xE : 0xF;
    pkt++;

    pkt->d[0] = 0;
    pkt->w[2] = 0;
    pkt->w[3] = 0x6C010027;
    pkt++;
    pkt->d[0] = D_0057EB90[0];
    pkt->d[1] = D_0057EB90[1];
    pkt++;

    pkt->d[0] = 0;
    pkt->w[2] = 0;
    pkt->w[3] = 0x6C010213;
    pkt++;
    pkt->d[0] = D_0057EB90[0];
    pkt->d[1] = D_0057EB90[1];
    pkt++;

    pkt->d[0] = 0;
    pkt->w[2] = 0;
    pkt->w[3] = 0x6C0100DE;
    pkt++;
    pkt->d[0] = D_0057EB90[0];
    pkt->d[1] = D_0057EB90[1];
    pkt++;

    pkt->d[0] = 0;
    pkt->w[2] = 0;
    pkt->w[3] = 0x6C0102CA;
    pkt++;
    pkt->d[0] = D_0057EB90[0];
    pkt->d[1] = D_0057EB90[1];
    pkt++;

    pkt->d[0] = 0;
    pkt->w[2] = 0;
    pkt->w[3] = 0x6C010028;
    pkt++;
    pkt->d[0] = *(u64 *)(p + 0x18);
    pkt->d[1] = 0x16;
    pkt++;

    pkt->d[0] = 0;
    pkt->w[2] = 0;
    pkt->w[3] = 0x6C010214;
    pkt++;
    pkt->d[0] = *(u64 *)(p + 0x18);
    pkt->d[1] = 0x16;
    pkt++;

    pkt->d[0] = 0;
    pkt->w[2] = 0;
    pkt->w[3] = 0x6C010026;
    func_00173828(&f0, &f1, &f2);
    pkt++;

    pkt->f[0] = -(255.0f / (f1 - f0));
    pkt->f[1] = 255.0f - f2;
    pkt->f[2] = -f0;
    pkt->w[3] = 0;
    pkt++;

    tag0.bf.NLOOP = 0;
    tag0.bf.EOP = 0;
    tag0.bf.PRE = 1;
    tag0.bf.PRIM = 0x50;
    tag0.bf.FLG = 0;
    tag0.bf.NREG = 3;
    tag0.bf.REGS0 = 2;
    tag0.bf.REGS1 = 1;
    tag0.bf.REGS2 = 4;

    tag1 = tag0;
    tag0.bf.PRIM |= 4;
    tag1.bf.PRIM |= 3;

    pkt->d[0] = 0;
    pkt->w[2] = 0;
    pkt->w[3] = 0x6C020024;
    pkt++;

    pkt->q = tag0.q;
    pkt++;
    pkt->q = tag1.q;
    return pkt + 1;
}

void *func_0010EF98(QwPkt *pkt)
{
    pkt->q = 0;
    pkt->w[3] = 0x51000007;
    pkt++;
    pkt->d[0] = 0x6000000000008001UL;
    pkt->d[1] = 0x0EEEEEEE;
    pkt++;
    pkt->d[0] = 0x7000F;
    pkt->d[1] = 0x48;
    pkt++;
    pkt->d[0] = 0x44;
    pkt->d[1] = 0x43;
    pkt++;
    pkt->d[0] = 0;
    pkt->d[1] = 0x49;
    pkt++;
    if (D_00303714) {
        pkt->d[0] = 0x25;
    } else {
        pkt->d[0] = 0x5;
    }
    pkt->d[1] = 0x15;
    pkt++;
    pkt->d[0] = 0;
    pkt->d[1] = 0x9;
    pkt++;
    pkt->d[0] = 0x1;
    pkt->d[1] = 0x46;
    return pkt + 1;
}

s32 _m2c_func_0010F060_func_0010EBD8(s32) __asm__("func_0010EBD8");
void _m2c_func_0010F060_func_0010EF98(s32 *) __asm__("func_0010EF98");
extern u_long128 _m2c_func_0010F060_D_00578E00 __asm__("D_00578E00");
/* DEBT(CAST) */
s32 func_0010F060(u_long128 *arg0) {
    _m2c_func_0010F060_func_0010EF98(&D_0057EBA0);
    *arg0 = _m2c_func_0010F060_D_00578E00;
    return _m2c_func_0010F060_func_0010EBD8(((u_long128 *)((u8 *)arg0 + (0x10))));
}

/* DEBT(CAST) */
void *func_0010F0A8(void *arg0) {
    (*(s64 *)((u8 *)(arg0) + (0))) = 0x10000001;
    (*(s32 *)((u8 *)(arg0) + (8))) = 0x11000000;
    (*(s32 *)((u8 *)(arg0) + (0xC))) = 0x11000000;
    arg0 = (u8 *)arg0 + 0x10;
    (*(s64 *)((u8 *)(arg0) + (8))) = 0x11000000;
    (*(s64 *)((u8 *)(arg0) + (0))) = 0;
    return (u8 *)arg0 + 0x10;
}

void *func_0010F0D8(QwPkt *pkt, s32 idx)
{
    u8 *p = ((u8 **)D_0057EB7C)[idx];
    QwPkt unused;

    pkt->d[0] = 0x10000002;
    pkt->w[2] = 0x10000000;
    pkt->w[3] = 0x6C010023;
    pkt++;
    pkt->f[0] = (float)p[4] * D_0057EB80 * 2.0f;
    pkt->f[1] = (float)p[5] * D_0057EB84 * 2.0f;
    pkt->f[2] = (float)p[6] * D_0057EB88 * 2.0f;
    pkt->f[3] = (float)D_0057EB8C;
    pkt++;
    pkt->d[0] = 0x14000000;
    pkt->d[1] = 0;
    return pkt + 1;
}

extern s32 D_0057EB70;
extern s32 D_0057EB78;

QwPkt *func_0010F1A0(QwPkt *pkt, s32 idx)
{
    u8 *base = (u8 *)D_003036A8;
    u8 *ent;

    if (base == 0) {
        return pkt;
    }
    ent = base + (idx << 5);
    D_0057EB78 = (s32)ent;
    if (D_0057EB70 == 2) {
        pkt->q = 0x10000007U;
    } else {
        pkt->q = 0x10000009U;
    }
    pkt++;
    {
        register u32 w3 __asm__("$2") = 0x51000004;
        register u32 w2 __asm__("$3");
        __asm__("" : "+r"(w3));
        pkt->q = 0;
        w2 = 0x10000000;
        __asm__("" : "+r"(w2) : "r"(w3));
        pkt->w[3] = w3;
        __asm__ volatile("" : : : "memory");
        pkt->w[2] = w2;
        __asm__ volatile("" : : : "memory");
    }
    {
        register u64 gif __asm__("$4") = 0x3000000000008001UL;
        register u64 v_eee __asm__("$3");
        register u64 v_3f __asm__("$2");
        register u64 v_7 __asm__("$5");
        register u64 v_43 __asm__("$6");
        s32 mode;
        register s32 two __asm__("$4");

        __asm__ volatile("" : "+r"(gif));
        pkt++;
        v_eee = 0xEEE;
        pkt->d[0] = gif;
        v_3f = 0x3F;
        __asm__ volatile("" : "+r"(v_3f) : : "memory");
        pkt->d[1] = v_eee;
        v_7 = 7;
        __asm__ volatile("" : "+r"(v_7) : : "$6", "memory");
        mode = D_0057EB70;
        __asm__ volatile("" : "+r"(mode) : : "memory");
        pkt++;
        pkt->d[1] = v_3f;
        __asm__ volatile("" : : : "memory");
        v_43 = 0x43;
        __asm__ volatile("" : "+r"(v_43) : : "memory");
        pkt++;
        two = 2;
        __asm__ volatile("" : "+r"(two) : : "memory");
        pkt->d[0] = *(u64 *)(ent + 0x18);
        pkt->d[1] = v_7;
        pkt++;
        pkt->w[0] = *(s8 *)(ent + 0x11);
        pkt->w[1] = *(s8 *)(ent + 0x12);
        pkt->d[1] = v_43;
        pkt++;
        if (mode == two) {
        u64 tex;
        pkt->q = 0;
        pkt->w[3] = 0x6C010027;
        pkt++;
        tex = *(u64 *)(ent + 0x18);
        pkt->d[1] = 0x17;
        pkt->d[0] = tex;
        pkt++;
    } else {
        u64 tex;
        pkt->q = 0;
        pkt->w[3] = 0x6C0100DF;
        pkt++;
        tex = *(u64 *)(ent + 0x18);
        pkt->d[1] = 0x17;
        pkt->d[0] = tex;
        pkt++;
        pkt->q = 0;
        pkt->w[3] = 0x6C0102CB;
        pkt++;
        tex = *(u64 *)(ent + 0x18);
        pkt->d[1] = 0x17;
        pkt->d[0] = tex;
        pkt++;
    }
    }
    return pkt;
}

s32 func_0010F308(QwPkt *pkt, s32 mode)
{
    s32 ret = 0;

    if (mode == 0 && D_0057EB70 != 0) {
        D_0057EB70 = 0;
        mode = 1;
    } else {
        D_0057EB70 = mode;
    }
    if (mode == 1) {
        pkt->d[0] = 0;
        pkt->w[2] = 0;
        pkt->w[3] = 0x6C010027;
        pkt++;
        pkt->d[0] = D_0057EB90[0];
        pkt->d[1] = D_0057EB90[1];
        pkt++;
        {
            register s32 p78 __asm__("$3") = D_0057EB78;
            if (p78 != 0) {
                register u_long128 z __asm__("$4") = 0;
                register u8 *p __asm__("$5") = (u8 *)p78;
                register u64 c17 __asm__("$7") = 0x17;
                register u32 tag2 __asm__("$2");
                pkt->q = z;
                pkt->w[3] = 0x6C0100DF;
                pkt++;
                pkt->d[0] = *(u64 *)(p + 0x18);
                pkt->d[1] = c17;
                pkt++;
                tag2 = 0x6C0102CB;
                pkt->q = z;
                pkt->w[3] = tag2;
                pkt++;
                pkt->d[0] = *(u64 *)(p + 0x18);
                pkt->d[1] = c17;
            } else {
                pkt->q = 0;
                pkt->w[3] = 0x6C0100DF;
                pkt++;
                pkt->d[0] = 0;
                pkt->d[1] = 1;
                pkt++;
                pkt->q = 0;
                pkt->w[3] = 0x6C0102CB;
                pkt++;
                pkt->d[0] = 0;
                pkt->d[1] = 1;
            }
        }
        ret = 6;
    } else if (mode == 2) {
        u8 *p = (u8 *)D_0057EB78;
        if (p != 0) {
            pkt->q = 0;
            pkt->w[3] = 0x6C010027;
            pkt++;
            pkt->d[0] = *(u64 *)(p + 0x18);
            pkt->d[1] = 0x17;
            ret = 2;
        }
    }
    return ret;
}

typedef struct {
    u64 NLOOP : 15;
    u64 EOP : 1;
    u64 id : 14;
    u64 pad1 : 16;
    u64 PRE : 1;
    u64 PRIM : 11;
    u64 FLG : 2;
    u64 NREG : 4;
    u64 REGS0 : 4;
    u64 REGS1 : 4;
    u64 REGS2 : 4;
    u64 REGS3 : 4;
    u64 REGS4 : 4;
    u64 REGS5 : 4;
    u64 REGS6 : 4;
    u64 REGS7 : 4;
    u64 REGS8 : 4;
    u64 REGS9 : 4;
    u64 REGS10 : 4;
    u64 REGS11 : 4;
    u64 REGS12 : 4;
    u64 REGS13 : 4;
    u64 REGS14 : 4;
    u64 REGS15 : 4;
} ChrGifTag;

void func_0010F468(u8 *dst)
{
    ChrGifTag tag0;
    ChrGifTag tag1;
    ChrGifTag tag2;
    ChrGifTag tag3;
    u32 rgba[4];
    u32 reg[4];
    s32 flag;

    *(u_long128 *)&tag0 = 0;
    tag0.NLOOP = 1;
    tag0.EOP = 0;
    tag0.PRE = 0;
    tag0.FLG = 0;
    tag0.NREG = 2;
    tag0.REGS0 = 1;
    tag0.REGS1 = 0xE;

    *(u_long128 *)&tag2 = 0;
    *(u_long128 *)&tag1 = 0;

    rgba[0] = *(u8 *)&D_0057EB46;
    rgba[1] = *(u8 *)&D_0057EB47;
    rgba[2] = *(u8 *)&D_0057EB48;
    rgba[3] = 0xFF;

    reg[0] = ((u8)D_0057EB49 != 0) ? 2 : 0;
    reg[2] = 0x22;

    flag = D_0057EB43;
    if (*(u8 *)&D_0057EB46 != 0 || *(u8 *)&D_0057EB47 != 0 || *(u8 *)&D_0057EB48 != 0) {
        flag = 0;
    }

    tag2.NLOOP = 0;
    tag2.EOP = 0;
    tag2.PRE = 1;
    tag2.PRIM = (flag != 0) ? 0x350 : 0x200;
    tag2.FLG = 0;
    tag2.NREG = 2;
    tag2.REGS0 = 3;
    tag2.REGS1 = 4;

    tag3 = tag2;
    tag2.PRIM |= 0xC;
    tag3.PRIM |= 0xB;

    tag1.NLOOP = 1;
    tag1.EOP = 1;
    tag1.PRE = 0;
    tag1.FLG = 0;
    tag1.NREG = 1;
    tag1.REGS0 = 0xE;

    *(u_long128 *)(dst + 0x170) = *(u_long128 *)&tag0;
    *(u_long128 *)(dst + 0x180) = *(u_long128 *)rgba;
    *(u_long128 *)(dst + 0x190) = *(u_long128 *)reg;
    *(u_long128 *)(dst + 0x1A0) = *(u_long128 *)&tag1;
    *(u_long128 *)(dst + 0x1B0) = *(u_long128 *)&tag2;
    *(u_long128 *)(dst + 0x1C0) = *(u_long128 *)&tag3;
}

void func_002DCE80(void *a, void *b, void *c);

void Sg_VectorToMatrix(float (*m)[4], float *v, int axes)
{
    float a[4];
    float b[4];
    float c[4];
    float d[4];
    float up[4];
    int r;

    up[2] = 1.0f;
    up[0] = 0.0f;
    up[1] = 0.0f;
    func_002DCEC8(c, v);
    func_002DCE80(a, up, c);
    func_002DCEC8(b, a);
    func_002DCE80(a, b, c);
    func_002DCEC8(d, a);
    func_002DD128(m);
    r = (axes >> 8) & 0xF;
    m[r][0] = b[0];
    m[r][1] = b[1];
    m[r][2] = b[2];
    r = (axes >> 4) & 0xF;
    m[r][0] = d[0];
    m[r][1] = d[1];
    m[r][2] = d[2];
    r = axes & 0xF;
    m[r][0] = c[0];
    m[r][1] = c[1];
    m[r][2] = c[2];
}

typedef union QwVec4 {
    float f[4];
    u64 d[2];
    u_long128 q;
} QwVec4;

extern float D_00303760[4][4];
extern QwVec4 D_0057EC20[4];
extern QwVec4 D_0057EC60;
extern QwVec4 D_0057EC70;
extern float D_0057EB4C;
extern float D_0057EB50;
void func_00119548(float *);
void func_002DCF00(void *, void *);

typedef struct Dst10F818 {
    u8 pad0[0x1D0];
    u32 w1D0;
    u32 w1D4;
    u32 w1D8;
    u32 w1DC;
    u_long128 q1E0;
    u_long128 q1F0;
    u_long128 q200;
    u_long128 q210;
    u_long128 q220;
} Dst10F818;

void func_0010F818(Dst10F818 *dst)
{
    float mat0[4][4];
    float mat1[4][4];

    func_002DD128(mat1);
    mat1[2][2] = 1000.0f;
    mat1[1][1] = 1000.0f;
    mat1[0][0] = 1000.0f;
    func_002DCE38(mat0, D_00303760, mat1);
    func_00119548(D_0057EC60.f);
    D_0057EC60.f[0] -= mat0[3][0];
    D_0057EC60.f[1] -= mat0[3][1];
    D_0057EC60.f[2] -= mat0[3][2];
    D_0057EC70.d[0] = D_0057EC60.d[0];
    D_0057EC70.d[1] = D_0057EC60.d[1];
    func_002DCF00(mat0, mat0);
    func_002DCE08(D_0057EC60.f, mat0, D_0057EC60.f);
    D_0057EC60.f[0] *= -1000.0f;
    D_0057EC60.f[1] *= -1000.0f;
    D_0057EC60.f[2] *= -1000.0f;
    func_002DCE08(D_0057EC70.f, mat0, D_0057EC70.f);
    func_002DCEC8(D_0057EC70.f, D_0057EC70.f);
    Sg_VectorToMatrix((float (*)[4])D_0057EC20, D_0057EC70.f, 0x12);
    func_002DCF00(D_0057EC20, D_0057EC20);
    D_0057EC60.f[3] = D_0057EB4C;
    D_0057EC70.f[3] = D_0057EB50;
    dst->w1D0 = (u8)D_0057EB54;
    dst->w1D4 = (u8)D_0057EB55;
    dst->w1D8 = (u8)D_0057EB56;
    dst->w1DC = (u8)D_0057EB57;
    dst->q220 = D_0057EC70.q;
    dst->q210 = D_0057EC60.q;
    dst->q1E0 = D_0057EC20[0].q;
    dst->q1F0 = D_0057EC20[1].q;
    dst->q200 = D_0057EC20[2].q;
}

/* DEBT(TYPE): global type guessed from the access width only */
void func_0010F9E0(u8 v)
{
    D_0057EB74 = v;
}

typedef struct { u8 b0, b1, b2, b3; u16 h4; u16 h6; u8 *p8; } Vu1Part;
typedef struct { u8 pad0[6]; u16 h6; u8 pad8[8]; Vu1Part *p10; } Vu1Hdr;
typedef struct { Vu1Hdr *p0; s32 w4; s32 w8; } Vu1Arg;
typedef struct { s8 a, b, c; } Vu1Mode;
extern u_long128 cv_303720[4] __asm__("D_00303720");
extern u_long128 cv_303820[4] __asm__("D_00303820");
extern u_long128 cv_3037E0[4] __asm__("D_003037E0");
extern u_long128 cv_3037A0[4] __asm__("D_003037A0");
extern u_long128 cv_303650[4] __asm__("D_00303650");
extern u_long128 cv_3036B0[4] __asm__("D_003036B0");
typedef union { u64 d[2]; struct { u64 NLOOP : 15; u64 EOP : 1; u64 pad16 : 16; u64 id : 14; u64 PRE : 1; u64 PRIM : 11; u64 FLG : 2; u64 NREG : 4; u64 regs; } bf; } Vu1Tag;
typedef struct { u64 NLOOP : 15; u64 EOP : 1; u64 pad16 : 16; u64 id : 14; u64 PRE : 1; u64 PRIM : 11; u64 FLG : 2; u64 NREG : 4; } Vu1Lo;
extern Vu1Tag cv_57EB60 __asm__("D_0057EB60");
extern const Vu1Mode cv_569640[] __asm__("D_00569640");
QwPkt *cv_func_0010DF00(void) __asm__("func_0010DF00");
QwPkt *cv_func_001238C8(QwPkt *, s32) __asm__("func_001238C8");
QwPkt *cv_func_001239CC(QwPkt *, u8 *, s32) __asm__("func_001239CC");
QwPkt *cv_func_0010E028(QwPkt *) __asm__("func_0010E028");

/* Builds the VU1 draw packet for one model: VIF/GIF setup, then one giftag + vertex run per part.
   The tag's low word is edited through a register copy (Vu1Lo) the way the original did;
   D_00569640 has to be const so its reads do not order against the packet stores. */
QwPkt *Ch_CreateVu1Packet(Vu1Arg *arg)
{
    u8 cur[3];
    volatile s32 wait;
    s32 next;
    s32 last;
    Vu1Hdr *hdr = arg->p0;
    QwPkt *pkt;
    QwPkt *head;
    Vu1Part *part;
    u8 *sub;
    s32 mode;
    s32 first;
    s32 i;
    s32 j;
    s32 spad;
    Vu1Tag *tag;
    s32 m;

    CALL_func_00123878_INT(arg->w8, arg->w4);
    if (D_003036A8 == 0) {
        D_0057EB44 = 0;
        D_0057EB43 = 0;
    }
    if (D_0057EB45 != 0) {
        D_0057EB42 = 1;
    }
    pkt = cv_func_0010DF00();
    pkt->d[1] = 0;
    pkt->d[0] = 0x10000025;
    pkt++;
    pkt->w[1] = 0x11000000;
    pkt->w[2] = 0x01000404;
    pkt->w[3] = 0x6C230000;
    pkt->w[0] = 0;
    pkt++;
    pkt[0].q = cv_303720[0];
    pkt[1].q = cv_303720[1];
    pkt[2].q = cv_303720[2];
    pkt[3].q = cv_303720[3];
    pkt[4].q = cv_303820[0];
    pkt[5].q = cv_303820[1];
    pkt[6].q = cv_303820[2];
    pkt[7].q = cv_303820[3];
    pkt[8].q = cv_3037E0[0];
    pkt[9].q = cv_3037E0[1];
    pkt[10].q = cv_3037E0[2];
    pkt[11].q = cv_3037E0[3];
    pkt[12].q = cv_3037A0[0];
    pkt[13].q = cv_3037A0[1];
    pkt[14].q = cv_3037A0[2];
    pkt[15].q = cv_3037A0[3];
    pkt[16].q = cv_303650[0];
    pkt[17].q = cv_303650[1];
    pkt[18].q = cv_303650[2];
    pkt[19].q = cv_303650[3];
    pkt[20].q = cv_3036B0[0];
    pkt[21].q = cv_3036B0[1];
    pkt[22].q = cv_3036B0[2];
    if (D_0057EB41 != 0) {
        func_0010F468((u8 *)pkt);
    }
    if (D_0057EB42 != 0) {
        func_0010F818((Dst10F818 *)pkt);
    }
    tag = &cv_57EB60;
    pkt += 0x23;
    pkt->w[1] = 0;
    pkt->w[0] = 0x14000002;
    pkt->w[2] = 0;
    pkt->w[3] = 0;
    last = -1;
    pkt++;
    mode = 0;
    D_0057EB78 = 0;
    first = 1;
    part = hdr->p10;
    cur[1] = 0xFF;
    cur[2] = 0xFF;
    cur[0] = 0xFF;
    next = 0;
    D_0057EB70 = -1;
    wait = 0;
    for (i = 0; i < hdr->h6; i++, part++) {
        if (cur[1] != part->b1) {
            cur[1] = part->b1;
            last = -1;
            pkt = func_0010F0D8(pkt, part->b1);
        }
        if (cur[2] != part->b2 && D_0057EB44 != 0) {
            cur[2] = part->b2;
            last = -1;
            pkt = func_0010F1A0(pkt, part->b2);
        }
        if (cur[0] != part->b0) {
            cur[0] = part->b0;
            tag->d[0] = 0x3000400000008000UL;
            {
                Vu1Lo t;
                Vu1Lo u;
                s32 prim;
                t = *(Vu1Lo *)tag;
                t.PRIM = (part->b0 & 1) ? 0xC : 0xB;
                *(Vu1Lo *)tag = t;
                prim = t.PRIM;
                if ((part->b0 & 2) && D_0057EB44 != 0) {
                    prim |= 0x110;
                }
                u = t;
                u.PRIM = prim;
                u.PRIM |= 0x240;
                *(Vu1Lo *)tag = u;
            }
            if (((yiGetRenderStatus() >> 3) ^ 1) & 1) {
                tag->bf.PRIM |= 0x20;
            }
            tag->d[1] = 0x413;
            mode = 0;
            if ((part->b0 & 4) || D_0057EB40 == 0) {
                mode = 1;
            }
            if ((part->b0 & 8) && D_0057EB42 != 0) {
                mode |= 2;
            }
            if (D_0057EB41 != 0) {
                mode |= 4;
            }
        }
        if (last != mode) {
            head = pkt;
            pkt->d[0] = 0x10000001;
            pkt->d[1] = 0;
            pkt++;
            last = mode;
            next = cv_569640[mode].b;
            j = cv_569640[mode].c;
            if (j != D_0057EB70 || cur[2] == 0xFF) {
                j = func_0010F308(pkt, j);
                head->d[0] = (j + 1) | 0x10000000;
                pkt += j;
            }
            pkt->w[1] = 0x03000027;
            pkt->w[2] = 0x020001EC;
            pkt->w[3] = cv_569640[mode].a | 0x14000000;
            pkt->w[0] = 0x11000000;
            pkt++;
        }
        if (part->b0 & 1) {
            sub = part->p8;
            for (j = 0; j < part->h4; j++) {
                spad = Sg_GetSpadPtr() + 0x1C00;
                *(volatile s32 *)0x1000D480 = spad & 0x3FF0;
                *(volatile s32 *)0x1000D410 = (s32)sub;
                *(volatile s32 *)0x1000D420 = sub[0];
                *(volatile s32 *)0x1000D400 = 0x100;
                m = sub[3] * 3;
                pkt->w[2] = first ? 0x11000000 : 0;
                pkt->d[0] = 0x10000000 | (m + 2);
                pkt->w[3] = (((m + 1) & 0xFF) << 16) | 0x6C008002;
                pkt++;
                *(Vu1Tag *)pkt = cv_57EB60;
                ((Vu1Tag *)pkt)->bf.NLOOP = sub[3];
                pkt++;
                sub += sub[0] << 4;
                while (*(volatile s32 *)0x1000D400 & 0x100) {
                    wait++;
                }
                first = next;
                pkt = cv_func_0010E028(cv_func_001238C8(pkt, spad));
            }
        } else {
            u8 *p = part->p8;
            m = part->h4 * 3;
            pkt->w[0] = (m + 2) | 0x10000000;
            pkt->w[2] = first ? 0x11000000 : 0;
            pkt->w[3] = (((m + 1) & 0xFF) << 16) | 0x6C008002;
            pkt->w[1] = 0;
            pkt++;
            first = next;
            *(Vu1Tag *)pkt = cv_57EB60;
            ((Vu1Tag *)pkt)->bf.NLOOP = part->h4;
            pkt = cv_func_001239CC(pkt + 1, p, part->h4);
            pkt->d[1] = 0;
            pkt->d[0] = 0x17000000;
            pkt = cv_func_0010E028(pkt + 1);
        }
    }
    return pkt;
}
