/* tu_298 0x270bb8-0x276e00: medium; pppYanagi (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/r6.h"
#include "ffx/w8.h"
#include "ffx/q6.h"
#include "ffx/s6.h"
#include "ffx/t6.h"
#include "ffx/w9.h"
#include "ffx/u4.h"
#include "ffx/v6.h"

typedef union {
    u_long128 q;
    unsigned long d[2];
    u32 w[4];
} QWunion_Yanagi;
typedef struct {
    QWunion_Yanagi *base;
    QWunion_Yanagi *ptr;
    s32 size;
} PrcPacket_Yanagi;

extern u8 D_00574210[];
extern u8 D_00574240[];
extern u8 D_00574258[];

void prcPacketDataClose(PrcPacket_Yanagi *arg0) {
    s32 diff;

    arg0->ptr->d[0] = 0x1000000000008000ULL;
    arg0->ptr->d[1] = 0;
    (++arg0->ptr)->q = 0x70000000;
    arg0->ptr++;
    diff = (s32)arg0->ptr - (s32)arg0->base;
    if (arg0->size < diff) {
        func_002EF240(D_00574210, D_00574240, D_00574258, 0x34);
    }
    arg0->base->q = 0;
    arg0->base->w[0] = (((u32)diff >> 4) - 2) | 0x10000000;
}

void func_00270C78(int *a)
{
    func_00270C80(*a);
}

void func_00270C80(int a)
{
    u32 *h = func_002DB6D8(2);

    func_002F8660(0);
    func_002DBA28(h, a);
    func_002DBF78(h, 0, 0);
}

void func_00270CD8(struct W3Whole *arg0) {
    float temp_f20;
    float temp_f20_2;
    float temp_f21;
    float temp_f22;
    float temp_f23;
    float temp_f24;
    float temp_f2;

    temp_f20 = ms_screen->f1C;
    temp_f24 = 512.0f / ms_screen->f10;
    temp_f23 = 416.0f / ms_screen->f14;
    temp_f22 = ms_screen->f08;
    temp_f21 = ms_screen->f0C;
    func_002DD128(arg0);
    temp_f2 = temp_f21 - temp_f22;
    temp_f20_2 = 2.0f * temp_f20;
    arg0->m[3][3] = 0.0f;
    arg0->m[2][3] = 1.0f;
    arg0->m[0][0] = (float) (temp_f20_2 / temp_f24);
    arg0->m[1][1] = (float) (temp_f20_2 / temp_f23);
    arg0->m[2][2] = (float) ((temp_f21 + temp_f22) / temp_f2);
    arg0->m[3][2] = (float) ((temp_f21 * -2.0f * temp_f22) / temp_f2);
}

int func_00270DD8(char *m, char *v, int n) {
    register int f __asm__("$2");
    int c;

    VU0_LQC2(4, 0, m);
    VU0_LQC2(5, 0x10, m);
    VU0_LQC2(6, 0x20, m);
    VU0_LQC2(7, 0x30, m);
    f = 0x3F;
loop:
    VU0_LQC2(8, 0, v);
    MIPS_ADDI(v, 0x10);
    VU0_OP("vmulax.xyzw ACC, $vf4, $vf8x");
    VU0_OP("vmadday.xyzw ACC, $vf5, $vf8y");
    VU0_OP("vmaddaz.xyzw ACC, $vf6, $vf8z");
    VU0_OP("vmaddw.xyzw $vf9, $vf7, $vf8w");
    VU0_OP("vclipw.xyz $vf9, $vf9w");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_CFC2_NI(c, 18);
    f &= c;
    if (f != 0) {
        MIPS_ADDI(n, -1);
        if (n > 0) {
            goto loop;
        }
    }
    return f;
}

void func_00270E40(float *v, float *d, int mode)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (mode == 0) {
            v[i] += func_002B3DB0(d[i]);
        } else {
            v[i] += func_002B3DB0(d[i]) * func_002B3DF8(1.0f);
        }
    }
}

void func_00270EE8(float *v, float *d, int mode)
{
    float r = func_002B3DB0(1.0f);

    if (mode == 0) {
        r = 2.0f * r;
    } else {
        r = r + func_002B3DB0(1.0f);
    }
    v[0] += d[0] * r - d[0];
    v[1] += d[1] * r - d[1];
    v[2] += d[2] * r - d[2];
}

void func_00270FA8(u64 tex0)
{
    func_002EF240(D_00574270, (int)(tex0 & 0x3FFF), (int)((tex0 >> 14) & 0x3F), (int)((tex0 >> 20) & 0x3F),
                  (int)((tex0 >> 26) & 0xF), (int)((tex0 >> 30) & 0xF), (int)((tex0 >> 34) & 1), (int)((tex0 >> 35) & 3));
    func_002EF240(D_005742A8, (int)((tex0 >> 37) & 0x3FFF), (int)((tex0 >> 51) & 0xF), (int)((tex0 >> 55) & 1),
                  (int)((tex0 >> 56) & 0x1F), (int)(tex0 >> 61));
}

extern char D_005742D8[];
extern char D_005742E8[];

void prcPrintMatrix(float (*m)[4])
{
    func_002EF240(D_005742D8);
    func_002EF240(D_005742E8, func_002ED038(m[0][0]), func_002ED038(m[0][1]), func_002ED038(m[0][2]), func_002ED038(m[0][3]));
    func_002EF240(D_005742E8, func_002ED038(m[1][0]), func_002ED038(m[1][1]), func_002ED038(m[1][2]), func_002ED038(m[1][3]));
    func_002EF240(D_005742E8, func_002ED038(m[2][0]), func_002ED038(m[2][1]), func_002ED038(m[2][2]), func_002ED038(m[2][3]));
    func_002EF240(D_005742E8, func_002ED038(m[3][0]), func_002ED038(m[3][1]), func_002ED038(m[3][2]), func_002ED038(m[3][3]));
}

void prcPrintPacket(u64 *p, u64 *end)
{
    u64 tag;
    u64 regs;
    int nloop;
    int nreg;
    int i;
    int j;

    while (p < end) {
        tag = p[0];
        regs = p[1];
        nreg = tag >> 60;
        nloop = tag & 0x7FFF;
        func_002EF240(D_005742F8, nloop, nreg, regs, p, tag, regs);
        p += 2;
        for (i = 0; i < nloop; i++) {
            for (j = 0; j < nreg; j++) {
                switch (regs & 0xF) {
                case 3:
                    func_002EF240(D_00574328);
                    func_002EF240(D_00574338, func_002ED038(((float *)p)[0]), func_002ED038(((float *)p)[1]));
                    break;
                case 5:
                    func_002EF240(D_00574340);
                    func_002EF240(D_00574350, ((u32 *)p)[0] >> 4, ((u32 *)p)[1] >> 4, ((u32 *)p)[2]);
                    break;
                case 14:
                    func_002EF240(D_00574360);
                    func_002EF240(D_00574370, p[0]);
                    func_002EF240(D_00574380, p[1]);
                    break;
                case 0:
                case 1:
                case 2:
                case 4:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 15:
                    break;
                }
                p += 2;
                regs >>= 4;
            }
        }
    }
}

int func_002713C0(T6_PObj *o, T6_PKey *k, ScriptCtx *ctx)
{
    T6_PSysW *s = SLOT_WORK(T6_PSysW, o, ctx, 0);

    s->parts = pppMemAlloc(D_006A3924, D_006A3924->sub, k->count * 0xA0);
    if (s->parts == 0) {
        return 0;
    }
    func_002EF0D0(s->parts, 0, k->count * 0xA0);
    s->aux = pppMemAlloc(D_006A3924, D_006A3924->sub, 0xC);
    if (s->aux == 0) {
        return 0;
    }
    s->rec = pppMemAlloc(D_006A3924, D_006A3924->sub, s->nrec * 8);
    if (s->rec == 0) {
        return 0;
    }
    func_002EF0D0(s->rec, 0, s->nrec * 8);
    return 1;
}

void func_002714A0(T6_PObj *o, ScriptCtx *ctx)
{
    T6_PLife *life = *o->life;
    T6_PSysW *s = SLOT_WORK(T6_PSysW, o, ctx, 0);

    func_002DD128(s);
    s->w48 = 0;
    s->parts = 0;
    s->w4C = 0;
    s->aux = 0;
    s->nrec = (life->len2 - life->start2) / 4096 + 1;
    s->rec = 0;
    s->done = 0;
}

void func_00271528(T6_PObj *o, ScriptCtx *ctx)
{
    T6_PSysW *s = SLOT_WORK(T6_PSysW, o, ctx, 0);

    if (s->parts != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, s->parts);
        s->parts = 0;
    }
    if (s->aux != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, s->aux);
        s->aux = 0;
    }
    if (s->rec != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, s->rec);
        s->rec = 0;
    }
}

void func_002715A8(T6_PObj *o, T6_PKey *k, ScriptCtx *ctx)
{
    T6_PLife *life = *o->life;
    T6_PSysW *s = SLOT_WORK(T6_PSysW, o, ctx, 0);
    T6_PRec *src;
    Particle *p;
    int t;
    int i;
    int n;

    if (k->id == 0xFFFF) {
        return;
    }
    if (D_006A3924->tbl[k->id] == 0) {
        return;
    }
    if (s->parts == 0 && !func_002713C0(o, k, ctx)) {
        return;
    }
    t = o->t;
    n = t / 4096;
    if (s->done == 0 && n < s->nrec) {
        src = SLOT_WORK(T6_PRec, o, ctx, 1);
        s->rec[n].h[0] = src->h[0];
        s->rec[n].h[1] = src->h[1];
        s->rec[n].h[2] = src->h[2];
        s->rec[n].h[3] = src->h[3];
    }
    if (t >= life->len - 0x1000) {
        p = s->parts;
        n = k->count;
        for (i = 0; i < n; i++, p++) {
            if (p->flags & 1) {
                break;
            }
        }
        if (i < n) {
            o->t = t - 0x1000;
        }
        s->done = 1;
    }
    if (D_006A3BC4 == 0 && ppvMng->b1D == 0) {
        func_002718A0(o, k, ctx);
    }
    func_00271988(o, k, ctx, s);
    if (D_006A3BC4 == 0) {
        func_002725B8(k, s);
    }
}

void func_00271788(int *a)
{
    func_00270C78(a);
}

extern void op_rot_m_z(void *, void *, float);

/* DEBT(CAST) */ /* DEBT(FAKE) */
void func_00271790(void *arg0, void *arg1, void *arg2) {
    u8 *s0 = (u8 *)arg0;
    u8 *s1 = (u8 *)arg1;
    register float f1 __asm__("$f1");
    register float f0 __asm__("$f0");
    register s32 z __asm__("$0");
    register void *a0 __asm__("$4");
    register void *a1 __asm__("$5");
    register s32 a2 __asm__("$6");

    *(s16 *)(s0 + 4) = 0;
    *(s16 *)(s0 + 6) = 0;
    *(s32 *)(s0 + 8) = 0;
    *(s32 *)(s0 + 0) |= 1;
    VU0_SQC2(0, 0, s0 + 0x10);

    f1 = *(float *)(s1 + 0x40);
    a0 = s0 + 0x20;
    a1 = s1 + 0x50;
    a2 = 0;
    *(float *)(s0 + 0x20) = f1;
    f0 = *(float *)(s1 + 0x44);
    *(float *)(s0 + 0x24) = f0;
    f1 = *(float *)(s1 + 0x48);
    __asm__("" : "=r"(z) : "f"(f1), "r"(a0), "r"(a1), "r"(a2));
    *(s32 *)(s0 + 0x2C) = z;
    __asm__ volatile("" : "+f"(f1) : : "memory");
    *(float *)(s0 + 0x28) = f1;
    func_00270E40((float *)a0, (float *)a1, a2);

    f1 = *(float *)(s1 + 0x70);
    a0 = s0 + 0x30;
    a1 = s1 + 0x80;
    a2 = 0;
    *(float *)(s0 + 0x30) = f1;
    f0 = *(float *)(s1 + 0x74);
    *(float *)(s0 + 0x34) = f0;
    f1 = *(float *)(s1 + 0x78);
    __asm__("" : "=r"(z) : "f"(f1), "r"(a0), "r"(a1), "r"(a2));
    *(s32 *)(s0 + 0x3C) = z;
    __asm__ volatile("" : "+f"(f1) : : "memory");
    *(float *)(s0 + 0x38) = f1;
    func_00270EE8((float *)a0, (float *)a1, a2);

    f1 = *(float *)(s1 + 0x90);
    a0 = s0 + 0x50;
    *(float *)(s0 + 0x40) = f1;
    f0 = *(float *)(s1 + 0x94);
    *(float *)(s0 + 0x44) = f0;
    f1 = *(float *)(s1 + 0x98);
    __asm__("" : "=r"(z) : "f"(f1), "r"(a0));
    *(s32 *)(s0 + 0x4C) = z;
    __asm__ volatile("" : "+f"(f1) : : "memory");
    *(float *)(s0 + 0x48) = f1;
    VU0_SQC2(0, 0, a0);
    func_00270E40((float *)a0, (float *)(s1 + 0xB0), 0);

    func_002DD128(s0 + 0x60);
    op_rot_m_z((void *)(s0 + 0x60), (void *)(s0 + 0x60), (*(float *)(s0 + 0x58) * 4096.0f) / 360.0f);
}

/* DEBT(CAST) */ /* DEBT(FAKE) */
void func_002718A0(T6_PObj *o, T6_PKey *k, ScriptCtx *ctx) {
    u8 *arg0 = (u8 *)o;
    u8 *arg1 = (u8 *)k;
    u8 *arg2 = (u8 *)ctx;
    u8 *s1;
    u8 *s0;
    s32 i;
    register s32 v0 __asm__("$2");

    s1 = arg0 + (**(s32 **)(arg2 + 0xC) + 0xA0);
    v0 = *(s32 *)(s1 + 0x48);
    if (v0 == 0) {
        __asm__("" : "+r"(v0));
        for (i = 0; i < *(u8 *)(arg1 + 0xC0); i++) {
            s0 = *(u8 **)(s1 + 0x40) + *(s32 *)(s1 + 0x4C) * 0xA0;
            func_00271790(s0, arg1, s1);
            s0 += 0x10;
            VU0_SQC2(0, 0, s0);
            func_00270E40((float *)s0, (float *)(arg1 + 0x10), *(u8 *)(arg1 + 0x20));
            *(u32 *)(s1 + 0x4C) += 1;
            if (*(u32 *)(s1 + 0x4C) >= *(u32 *)(arg1 + 8)) {
                *(u32 *)(s1 + 0x4C) = 0;
            }
        }
        v0 = *(u8 *)(arg1 + 0xC1);
    }
    *(s32 *)(s1 + 0x48) = v0 - 1;
    __asm__ volatile("" : : : "memory");
}

typedef struct {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 flags;
    /* 0x04 */ u8 col[4];
    /* 0x08 */ u64 unk08;
    /* 0x10 */ void *mtx;
    /* 0x14 */ u8 *pkt;
    /* 0x18 */ u8 unk18;
    /* 0x1C */ void *mtx2;
    /* 0x20 */ u32 pad20[4];
} Pkt271988;

#define k ((u8 *)k_)
void func_00271988(T6_PObj *o, T6_PKey *k_, ScriptCtx *ctx, T6_PSysW *s_)
{
    Pkt271988 pkt;
    float m30[4][4] __attribute__((aligned(16)));
    float m70[4][4] __attribute__((aligned(16)));
    float mB0[4][4] __attribute__((aligned(16)));
    float mF0[4][4] __attribute__((aligned(16)));
    float m130[4][4] __attribute__((aligned(16)));
    float m170[4][4] __attribute__((aligned(16)));
    float m1B0[4][4] __attribute__((aligned(16)));
    float m1F0[4][4] __attribute__((aligned(16)));
    u8 *s = (u8 *)s_;
    u8 **entry;
    u8 *shape;
    u8 *data;
    u8 *part;
    float *w;
    s32 n;
    s32 i;
    float zero;

    if (*(u32 *)(k + 4) == 0xFFFF) {
        return;
    }
    entry = *(u8 ***)((u8 *)D_006A3924 + 0x24) + *(u32 *)(k + 4);
    pkt.flags = 0;
    if (k[0xC2] != 0) {
        pkt.flags = 0x800;
    }
    if (k[0xC3] != 0) {
        pkt.flags |= 0x400;
    }
    if (k[0xC4] != 0) {
        pkt.mtx2 = m70;
    } else {
        pkt.mtx2 = 0;
    }
    pkt.unk18 = 0;
    data = *entry;
    zero = 0.0f;
    pkt.unk08 = 0;
    pkt.mtx = m30;
    func_002DD0C0(mF0, D_006A3970);
    mF0[3][2] = zero;
    mF0[3][1] = zero;
    mF0[3][0] = zero;
    func_002DCF48(mF0, mF0);
    func_002DD0C0(m170, D_006A3930);
    func_002DCEC8(m170[0], m170[0]);
    func_002DCEC8(m170[1], m170[1]);
    func_002DCEC8(m170[2], m170[2]);
    m170[3][2] = zero;
    m170[3][1] = zero;
    m170[3][0] = zero;
    func_002DCF48(m170, m170);
    func_002DCE38(mF0, m170, mF0);
    func_002DD128(m170);
    if (*(float *)(k + 0xE0) != zero || *(float *)(k + 0xE4) != zero || *(float *)(k + 0xE8) != zero) {
        m170[0][0] = *(float *)(k + 0xE0);
        m170[1][1] = *(float *)(k + 0xE4);
        m170[2][2] = *(float *)(k + 0xE8);
    } else {
        m170[2][2] = 1.0f;
        m170[1][1] = 1.0f;
        m170[0][0] = 1.0f;
    }
    m170[3][0] = *(float *)(k + 0xD0);
    m170[3][1] = *(float *)(k + 0xD4);
    m170[3][2] = *(float *)(k + 0xD8);
    func_002DD128(m130);
    VU0_MUL_MATRIX(m1B0, D_006A3A70, D_006A3970);
    VU0_MUL_MATRIX(m1F0, m1B0, D_006A3930);
    part = *(u8 **)(s + 0x40);
    w = (float *)((u8 *)o + (ctx->info->slot[2] + 0xA0));
    n = *(s32 *)(k + 8);
    for (i = 0; i < n; i++, part += 0xA0) {
        if (*(u32 *)part & 1) {
            /* DEBT(CAST): keys[h6].ofs of the shape header at +0x10; the integer sum keeps the index first */
            shape = data + *(s16 *)(((*(u16 *)(part + 6) << 3) + (s32)data) + 0x10);
            MMI_MUL_COLOR(pkt.col, *(u8 **)(s + 0x50) + (*(s32 *)(part + 8) << 3), (u8 *)ppvMng + 0x70);
            func_002DD128(mB0);
            mB0[0][0] = *(float *)(part + 0x30);
            mB0[1][1] = *(float *)(part + 0x34);
            mB0[2][2] = *(float *)(part + 0x38);
            VU0_MUL_MATRIX(mB0, part + 0x60, mB0);
            m130[3][0] = *(float *)(part + 0x10) + w[0];
            m130[3][1] = *(float *)(part + 0x14) + w[1];
            m130[3][2] = *(float *)(part + 0x18) + w[2];
            VU0_MUL_MATRIX(m30, mF0, mB0);
            VU0_MUL_MATRIX(m30, m130, m30);
            VU0_MUL_MATRIX(m30, m1F0, m30);
            if (k[0xC4] != 0) {
                VU0_MUL_MATRIX(m70, mF0, mB0);
                switch (k[0xF0]) {
                case 0:
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, m1F0, m70);
                    break;
                case 1:
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, D_006A3930, m70);
                    VU0_MUL_MATRIX(m70, D_006A3970, m70);
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, D_006A3A70, m70);
                    break;
                case 2:
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, D_006A3930, m70);
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, m1B0, m70);
                    break;
                }
            }
            pkt.pkt = D_006A3BCC;
            D_006A3BCC = (u8 *)func_002CD590(shape, &pkt);
        }
    }
}
#undef k


void func_002725B8(PtEmitter *e, PtOwner *o)
{
    PtAnim *anim = D_006A3924->tbl[e->id];
    Particle *p = o->parts;
    PtKey *k;
    int i;
    u16 f;
    int n = e->count;

    for (i = 0; i < n; i++, p++) {
        if (p->flags & 1) {
            p->age++;
            k = &anim->keys[p->frame];
            if (p->age >= o->nrec) {
                p->flags &= ~1;
            }
            p->vel.x += e->vel.x;
            p->vel.y += e->vel.y;
            p->vel.z += e->vel.z;
            func_002DD020(&p->v10, &p->v10, &p->vel);
            p->acc.x += e->acc.x;
            p->acc.y += e->acc.y;
            p->acc.z += e->acc.z;
            p->pos.x += p->acc.x;
            p->pos.y += p->acc.y;
            p->pos.z += p->acc.z;
            p->time += e->speed.h;
            if (p->time >= k->dur) {
                p->time -= k->dur;
                f = p->frame;
                if (++p->frame >= anim->frames) {
                    if (k->flags & 0x80) {
                        p->frame = 0;
                    } else {
                        p->frame = f;
                    }
                    p->time = 0;
                }
            }
        }
    }
}

typedef struct {
    u8 pad00[0x40];
    float f40;
    float f44;
    float f48;
    float f4C;
    float f50;
    float f54;
    float f58;
    float f5C;
    float f60;
    float f64;
    void *p68;
    void *p6C;
    void *p70;
    u8 b74;
    u8 b75;
    u8 b76;
    u8 b77;
} YanagiWork272780;

int func_00272780(u8 *arg0, YanagiWork272780 *arg1)
{
    volatile u8 pad[0x20];
    u8 *s2;
    void *s1;
    void *p;
    int i;
    u8 *src;
    u16 *d;
    u16 *s;
    float f0;

    u8 b51;

    (void)pad;
    s2 = (u8 *)D_006A3924->res[*(s32 *)(arg0 + 4)].shape;
    f0 = 0.0f;
    arg1->f48 = f0;
    arg1->f44 = f0;
    arg1->f40 = f0;
    arg1->f64 = f0;
    arg1->f60 = f0;
    arg1->f5C = f0;
    arg1->f58 = f0;
    arg1->f54 = f0;
    arg1->f50 = f0;
    arg1->p68 = 0;
    arg1->p6C = 0;
    arg1->p70 = arg0;
    b51 = *(u8 *)(arg0 + 0x51);
    arg1->b76 = 0;
    arg1->b74 = b51;
    arg1->b75 = 0;
    s1 = (void *)func_0019CFE0(*(u8 *)(arg0 + 0x50));
    if (s1 != 0) {
        func_0019D030(s1, *(unsigned long *)(s2 + *(s32 *)(s2 + 4) + 8));
        arg1->b76 = arg1->b75 = func_0019D010(s1);
    }
    if (*(float *)(arg0 + 0x20) == f0 && *(float *)(arg0 + 0x24) == f0 && *(float *)(arg0 + 0x28) == f0) {
        arg1->b77 = 0;
    } else {
        arg1->b77 = 1;
    }
    if (arg1->b77 != 0) {
        p = pppMemAlloc(D_006A3924, D_006A3924->sub, *(s16 *)(s2 + 0x12) * 6);
        arg1->p68 = p;
        if (p == 0) {
            return 0;
        }
        p = pppMemAlloc(D_006A3924, D_006A3924->sub, *(s16 *)(s2 + 0x12));
        arg1->p6C = p;
        if (p == 0) {
            return 0;
        }
        func_002EF0D0(p, 1, *(s16 *)(s2 + 0x12));
        src = s2 + *(s32 *)(s2 + 8);
        for (i = 0; i < *(s16 *)(s2 + 0x12); i++) {
            s = (u16 *)((int)(i * 6) + (int)src);
            d = (u16 *)((int)(i * 6) + (int)arg1->p68);
            d[0] = s[0];
            d[1] = s[1];
            d[2] = s[2];
        }
    }
    func_002DD128(arg1);
    return 1;
}

void func_00272978(char *base, ScriptCtx *ctx) {
    R6Wkw68w6Cw70 *w = SLOT_WORK(R6Wkw68w6Cw70, base, ctx, 2);

    w->w70 = w->w6C = w->w68 = 0;
}

void func_00272998(char *base, ScriptCtx *ctx)
{
    Wkf54f58f60f64 *w = SLOT_WORK(Wkf54f58f60f64, base, ctx, 2);

    w->f54 = w->f58 = w->f60 = w->f64 = 0.0f;
}

void func_002729C0(char *base, ScriptCtx *ctx)
{
    Wkp68p6C *w = SLOT_WORK(Wkp68p6C, base, ctx, 2);

    if (w->p68 != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, w->p68);
        w->p68 = 0;
    }
    if (w->p6C != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, w->p6C);
        w->p6C = 0;
    }
}

extern double func_002E8D40(double, double);
extern u8 *op1_md_draw(void *, void *);
extern u8 *D_006A3BCC;
extern s32 D_00303550;
extern Vec4 D_006A3B30[4];
extern Vec4 D_006A3B70[4];
extern float eff_sin_t[];

typedef struct {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 x04;
    /* 0x08 */ u16 x08;
    /* 0x0A */ u8 x0A;
    /* 0x0B */ u8 pad0B;
    /* 0x0C */ u32 x0C;
    /* 0x10 */ s32 x10;
    /* 0x14 */ s32 x14;
    /* 0x18 */ u8 col[4];
    /* 0x1C */ u32 x1C;
    /* 0x20 */ void *x20;
    /* 0x24 */ void *x24;
    /* 0x28 */ void *x28;
    /* 0x2C */ void *x2C;
    /* 0x30 */ void *x30;
    /* 0x34 */ u8 *x34;
    /* 0x38 */ u32 x38;
    /* 0x3C */ u32 x3C;
    /* 0x40 */ u32 x40;
    /* 0x44 */ void *x44;
    /* 0x48 */ u32 pad48[10];
} Draw272A28;

#define MUL_COL_272A28(dst_p, src_p, mng_p) { \
        register void *_d __asm__("$16") = (dst_p); \
        void *_s = (src_p); \
        void *_m = (mng_p); \
        __asm__ volatile("ld $8, 0(%0)" : : "r"(_s), "r"(_m), "r"(_d) : "$8", "memory"); \
        __asm__ volatile("ld $9, 0(%0)" : : "r"(_m), "r"(_s) : "$9", "memory"); \
        __asm__ volatile("pextlh $8, $0, $8" : : : "$8"); \
        __asm__ volatile("pextlh $9, $0, $9" : : : "$9"); \
        __asm__ volatile("pmulth $8, $8, $9" : : : "$8"); \
        __asm__ volatile("psrlw $8, $8, 19" : : : "$8"); \
        __asm__ volatile("ppach $8, $0, $8" : : : "$8"); \
        __asm__ volatile("ppacb $8, $0, $8" : : : "$8"); \
        __asm__ volatile("sw $8, 0(%0)" : : "r"(_d), "r"(_s), "r"(_m) : "memory"); \
    }

void func_00272A28(char *base, void *k, ScriptCtx *ctx)
{
    Draw272A28 draw;
    float mat[16] __attribute__((aligned(16)));
    u8 *w;
    u8 *mdl;
    u8 *mdl2;

    w = (u8 *)(base + (ctx->info->slot[2] + 0xA0));
    if (*(u32 *)((u8 *)k + 4) == 0xFFFF) {
        return;
    }
    mdl = ((u8 ***)((u8 *)D_006A3924 + 0x20))[0][(*(u32 *)((u8 *)k + 4) << 3) + 7];
    if (*(u32 *)(w + 0x70) == 0) {
        if (func_00272780(k, w) == 0) {
            return;
        }
    }
    if (D_006A3BC4 == 0) {
        if (*(u32 *)k == *(u32 *)(base + 0xC)) {
            *(float *)(w + 0x50) += *(float *)((u8 *)k + 0x08);
            *(float *)(w + 0x54) += *(float *)((u8 *)k + 0x0C);
            *(float *)(w + 0x58) += *(float *)((u8 *)k + 0x10);
            *(float *)(w + 0x5C) += *(float *)((u8 *)k + 0x14);
            *(float *)(w + 0x60) += *(float *)((u8 *)k + 0x18);
            *(float *)(w + 0x64) += *(float *)((u8 *)k + 0x1C);
        }
        *(float *)(w + 0x54) += *(float *)(w + 0x58);
        *(float *)(w + 0x50) += *(float *)(w + 0x54);
        *(float *)(w + 0x60) += *(float *)(w + 0x64);
        *(float *)(w + 0x5C) += *(float *)(w + 0x60);
        *(float *)(w + 0x50) = (float)func_002E8D40((double)*(float *)(w + 0x50), 32768.0);
        *(float *)(w + 0x5C) = (float)func_002E8D40((double)*(float *)(w + 0x5C), 32768.0);
        if (w[0x77] != 0) {
            s16 *dst = (s16 *)(mdl + *(u32 *)(mdl + 8));
            s16 *src = *(s16 **)(w + 0x68);
            u8 *flag = *(u8 **)(w + 0x6C);
            int i;
            for (i = 0; i < *(s16 *)(mdl + 0x12); i++, src += 3, dst += 3, flag++) {
                if (*flag != 0) {
                    float t = (float)(src[0] + src[2]);
                    u32 ix = (s32)((t + *(float *)(w + 0x40)) * *(float *)((u8 *)k + 0x40));
                    u32 iy = (s32)((t + *(float *)(w + 0x44)) * *(float *)((u8 *)k + 0x44));
                    u32 iz = (s32)((t + *(float *)(w + 0x48)) * *(float *)((u8 *)k + 0x48));
                    dst[0] = src[0] + (s32)(eff_sin_t[(ix >> 4) & 0xFFF] * *(float *)((u8 *)k + 0x20));
                    dst[1] = src[1] + (s32)(eff_sin_t[(iy >> 4) & 0xFFF] * *(float *)((u8 *)k + 0x24));
                    dst[2] = src[2] + (s32)(eff_sin_t[(iz >> 4) & 0xFFF] * *(float *)((u8 *)k + 0x28));
                }
            }
            *(float *)(w + 0x40) += *(float *)((u8 *)k + 0x30);
            *(float *)(w + 0x44) += *(float *)((u8 *)k + 0x34);
            *(float *)(w + 0x48) += *(float *)((u8 *)k + 0x38);
        }
        if (((u8 *)k)[0x51] != 0) {
            w[0x74]++;
            if (w[0x74] >= ((u8 *)k)[0x51]) {
                int anim = func_0019CFE0(((u8 *)k)[0x50]);
                if (anim != 0) {
                    w[0x75]++;
                    if (w[0x75] >= w[0x76]) {
                        w[0x75] = 0;
                    }
                    func_0019D008(anim, w[0x75]);
                }
                w[0x74] = 0;
            }
        }
    }
    MUL_COL_272A28(draw.col, base + (ctx->info->slot[0] + 0xA0), (u8 *)ppvMng + 0x70);
    if (draw.col[3] == 0) {
        return;
    }
    mdl2 = ((u8 ***)((u8 *)D_006A3924 + 0x20))[0][(*(u32 *)((u8 *)k + 4) << 3) + 7];
    draw.flags = 4;
    if (((u8 *)k)[0x54] != 0) {
        draw.flags |= 0x10;
    }
    if (((u8 *)k)[0x55] != 0) {
        draw.flags = (draw.flags & ~0x10) | 0x2000;
        draw.x30 = mat;
        func_002DCE38(mat, D_006A39B0, base + 0x10);
    } else {
        draw.x30 = 0;
    }
    if (((u8 *)k)[0x56] != 0) {
        draw.flags |= 0x200;
    }
    if (((u8 *)k)[0x57] != 0) {
        draw.flags |= 0x8;
    }
    draw.x04 = D_00303550;
    if (((u8 *)k)[0x52] == 0xFF) {
        draw.x08 = *(u16 *)(mdl2 + 0x16);
    } else {
        draw.x08 = *(u16 *)((u8 *)k + 0x52);
    }
    draw.x20 = base + 0x50;
    draw.x24 = D_006A3B70;
    draw.x28 = D_006A3B30;
    draw.x10 = (s32)(*(float *)(w + 0x50) * 65536.0f);
    draw.x2C = base + 0x10;
    draw.x14 = (s32)(*(float *)(w + 0x5C) * 65536.0f);
    draw.x34 = D_006A3BCC;
    draw.x38 = *(u32 *)(base + 0x90);
    draw.x3C = *(u32 *)(base + 0x94);
    draw.x0A = 0;
    draw.x0C = 0;
    draw.x1C = 0;
    draw.x44 = 0;
    draw.x40 = 0;
    D_006A3BCC = op1_md_draw(mdl2, &draw);
}

int func_00272F80(u8 *k, u8 *w)
{
    s16 minv[8];
    s16 maxv[8];
    T6_LtPt *vtx = 0;
    u8 *mdl;
    int i;
    int anim;

    u32 id;

    *(void **)&D_00372FF4 = w;
    id = *(u32 *)(k + 4);
    if (id == 0xFFFF) {
        return;
    }
    mdl = ((u8 ***)((u8 *)D_006A3924 + 0x20))[0][(id << 3) + 7];
    if (mdl == 0) {
        return;
    }
    func_002DD128(w);
    VU0_SQC2(0, 0, w + 0x40);
    VU0_SQC2(0, 0, w + 0x50);
    VU0_SQC2(0, 0, w + 0x60);
    *(float *)(w + 0x80) = *(float *)(w + 0x84) = *(float *)(w + 0x88) = *(float *)(w + 0x70) = *(float *)(w + 0x74) = *(float *)(w + 0x78) = 0.0f;
    if (*(s16 *)(mdl + 0x12) > 0) {
        vtx = (T6_LtPt *)(mdl + *(u32 *)(mdl + 8));
        minv[0] = maxv[0] = vtx[0].x;
        minv[1] = maxv[1] = vtx[0].y;
        minv[2] = maxv[2] = vtx[0].z;
        for (i = 1; i < *(s16 *)(mdl + 0x12); i++) {
            if (vtx[i].x < minv[0]) {
                minv[0] = vtx[i].x;
            } else if (vtx[i].z < minv[2]) {
                minv[2] = vtx[i].z;
            }
            if (vtx[i].x > maxv[0]) {
                maxv[0] = vtx[i].x;
            } else if (vtx[i].z > maxv[2]) {
                maxv[2] = vtx[i].z;
            }
        }
        *(float *)(w + 0x90) = (float)minv[0];
        *(float *)(w + 0x94) = (float)minv[1];
        *(float *)(w + 0x98) = (float)minv[2];
        *(float *)(w + 0xA0) = (float)maxv[0];
        *(float *)(w + 0xA4) = (float)maxv[1];
        *(float *)(w + 0xA8) = (float)maxv[2];
        *(float *)(w + 0xB0) = *(float *)(w + 0xA0) - *(float *)(w + 0x90);
        *(float *)(w + 0xB4) = *(float *)(w + 0xA8) - *(float *)(w + 0x98);
    }
    *(u32 *)(w + 0xD0) = 0;
    *(float *)(w + 0xB8) = *(float *)(w + 0xBC) = *(float *)(w + 0xC0) = *(float *)(w + 0xC4) = *(float *)(w + 0xC8) = *(float *)(w + 0xCC) = 0.0f;
    *(u8 **)(w + 0xDC) = k;
    w[0xE0] = k[0x81];
    w[0xE2] = 0;
    w[0xE1] = 0;
    anim = func_0019CFE0(k[0x80]);
    if (anim != 0) {
        func_0019D030(anim, *(u64 *)(mdl + *(u32 *)(mdl + 4) + 8));
        w[0xE2] = w[0xE1] = func_0019D010(anim);
    }
    w[0xE3] = 0;
    if (*(float *)(k + 0x20) != 0.0f || *(float *)(k + 0x24) != 0.0f || *(float *)(k + 0x28) != 0.0f) {
        w[0xE3] |= 1;
    }
    if (*(float *)(k + 0x50) != 0.0f || *(float *)(k + 0x54) != 0.0f || *(float *)(k + 0x58) != 0.0f) {
        w[0xE3] |= 2;
    }
    w[0xE5] = 0;
    w[0xE4] = 0;
    if (w[0xE3] != 0 && vtx != 0) {
        *(T6_LtPt **)(w + 0xD0) = (T6_LtPt *)pppMemAlloc(D_006A3924, D_006A3924->sub, *(s16 *)(mdl + 0x12) * 6);
        if (*(T6_LtPt **)(w + 0xD0) == 0) {
            return 0;
        }
        for (i = 0; i < *(s16 *)(mdl + 0x12); i++) {
            (*(T6_LtPt **)(w + 0xD0))[i].x = vtx[i].x;
            (*(T6_LtPt **)(w + 0xD0))[i].y = vtx[i].y;
            (*(T6_LtPt **)(w + 0xD0))[i].z = vtx[i].z;
        }
        *(s16 **)(w + 0xD4) = (s16 *)pppMemAlloc(D_006A3924, D_006A3924->sub, *(s16 *)(mdl + 0x12) * 2);
        if (*(s16 **)(w + 0xD4) == 0) {
            return 0;
        }
        *(s16 **)(w + 0xD8) = (s16 *)pppMemAlloc(D_006A3924, D_006A3924->sub, *(s16 *)(mdl + 0x12) * 2);
        if (*(s16 **)(w + 0xD8) == 0) {
            return 0;
        }
        for (i = 0; i < *(s16 *)(mdl + 0x12); i++) {
            (*(s16 **)(w + 0xD4))[i] = (s16)(((float)vtx[i].x - *(float *)(w + 0x90)) * 65536.0f / *(float *)(w + 0xB0));
            (*(s16 **)(w + 0xD8))[i] = (s16)(((float)vtx[i].z - *(float *)(w + 0x98)) * 65536.0f / *(float *)(w + 0xB4));
        }
    }
    return 1;
}

void func_00273488(char *base, ScriptCtx *ctx) {
    R6WkwD0wD4wD8wDC *w = SLOT_WORK(R6WkwD0wD4wD8wDC, base, ctx, 2);

    w->wDC = w->wD8 = w->wD4 = w->wD0 = 0;
}

void func_002734B0(char *base, ScriptCtx *ctx)
{
    WkfBCfC0fC8fCC *w = SLOT_WORK(WkfBCfC0fC8fCC, base, ctx, 2);

    w->fBC = w->fC0 = w->fC8 = w->fCC = 0.0f;
}

typedef struct Yanagi34D8Key {
    int w0;
    int id;
} Yanagi34D8Key;

typedef struct Yanagi34D8Work {
    u8 pad0[0xD0];
    T6_LtPt *pD0;
    void *pD4;
    void *pD8;
    Yanagi34D8Key *pDC;
} Yanagi34D8Work;

void func_002734D8(char *base, ScriptCtx *ctx)
{
    Yanagi34D8Work *w = SLOT_WORK(Yanagi34D8Work, base, ctx, 2);
    T6_LtShape *shape;
    T6_LtPt *dst;
    T6_LtPt *src;
    int i;

    if (w->pD0 != 0) {
        src = w->pD0;
        shape = D_006A3924->res[w->pDC->id].shape;
        dst = (T6_LtPt *)((char *)shape + shape->ofs);
        for (i = 0; i < shape->n; i++) {
            dst[i].x = src[i].x;
            dst[i].y = src[i].y;
            dst[i].z = src[i].z;
        }
        if (w->pD0 != 0) {
            func_00267028(D_006A3924, D_006A3924->sub, w->pD0);
            w->pD0 = 0;
        }
    }
    if (w->pD4 != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, w->pD4);
        w->pD4 = 0;
    }
    if (w->pD8 != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, w->pD8);
        w->pD8 = 0;
    }
    D_00372FF4 = 0;
}

/* Tier 1.5: tmp->x = length of src.xyz (one straight-line VU0 block; .word = vsqrt Q, $vf9z).
 * DEBT(REG): the block names $2 as clobbered scratch (the original inline helper evidently did); without it the
 * surrounding integer allocation differs. */
#define YANAGI_VEC_LENGTH(tmp, src) \
    __asm__ volatile( \
        "lqc2 $vf10, 0(%1)\n\tvmul.xyz $vf10, $vf10, $vf10\n\tvmove.xyz $vf9, $vf10\n\t" \
        "vaddx.y $vf9, $vf9, $vf9x\n\tvaddy.z $vf9, $vf9, $vf9y\n\t.word 0x4B0903BD\n\tvwaitq\n\t" \
        "vaddq.x $vf10, $vf0, Q\n\tsqc2 $vf10, 0(%0)" \
        : : "r"(tmp), "r"(src) : "$2", "memory")

extern void func_002DCF48(void *, void *);
extern void op_rt_m_yxz(void *, void *, void *, void *);
extern u8 D_006A3970[];
extern u8 D_006A3A70[];
extern void func_002DD0C0(void *, void *);

void func_002735F8(void *base_, void *k_, void *ctx_)
{
    Draw272A28 draw;
    float pos[4] __attribute__((aligned(16)));
    float box[4][4] __attribute__((aligned(16)));
    float rot[4] __attribute__((aligned(16)));
    float trans[4] __attribute__((aligned(16)));
    float scale[4] __attribute__((aligned(16)));
    float ofs[4] __attribute__((aligned(16)));
    float matA[16] __attribute__((aligned(16)));
    float matB[16] __attribute__((aligned(16)));
    float matC[16] __attribute__((aligned(16)));
    float matD[16] __attribute__((aligned(16)));
    float tmp[4] __attribute__((aligned(16)));
    float matE[16] __attribute__((aligned(16)));
    float matF[16] __attribute__((aligned(16)));
    float matG[16] __attribute__((aligned(16)));
    char *base = base_;
    u8 *k = k_;
    ScriptCtx *ctx = ctx_;
    u8 *w;
    u8 *mdl;
    u8 *mdl2;
    float len, stepx, stepz;
    int nz, nx, ix;
    int i;
    int t;
    u32 jx;
    u32 jy, jz;
    u16 *dst, *src, *d4, *d8;
    float px, py, pz;
    int ax, ay, az, mx, my, mz;

    w = (u8 *)(base + (ctx->info->slot[2] + 0xA0));
    if (*(u32 *)(k + 4) == 0xFFFF) {
        return;
    }
    mdl = ((u8 ***)((u8 *)D_006A3924 + 0x20))[0][(*(u32 *)(k + 4) << 3) + 7];
    if (mdl == 0) {
        return;
    }
    if (*(u32 *)(w + 0xDC) == 0) {
        if (func_00272F80(k, w) == 0) {
            return;
        }
    }
    /* DEBT(REG): second copy of the model pointer for the draw call at the bottom; with a single variable the
     * pointer is allocated differently (LEV 50). */
    mdl2 = mdl;
    if (D_006A3BC4 == 0) {
        if (w[0xE4] == 0) {
            if (*(u32 *)k == *(u32 *)(base + 0xC)) {
                *(float *)(w + 0xB8) += *(float *)(k + 0x08);
                *(float *)(w + 0xBC) += *(float *)(k + 0x0C);
                *(float *)(w + 0xC0) += *(float *)(k + 0x10);
                *(float *)(w + 0xC4) += *(float *)(k + 0x14);
                *(float *)(w + 0xC8) += *(float *)(k + 0x18);
                *(float *)(w + 0xCC) += *(float *)(k + 0x1C);
            }
            *(float *)(w + 0xBC) += *(float *)(w + 0xC0);
            *(float *)(w + 0xB8) += *(float *)(w + 0xBC);
            *(float *)(w + 0xC8) += *(float *)(w + 0xCC);
            *(float *)(w + 0xC4) += *(float *)(w + 0xC8);
        } else {
            *(float *)(w + 0xB8) += *(float *)(w + 0x60);
            *(float *)(w + 0xC4) += *(float *)(w + 0x64);
        }
        *(float *)(w + 0xB8) = (float)func_002E8D40((double)*(float *)(w + 0xB8), 32768.0);
        *(float *)(w + 0xC4) = (float)func_002E8D40((double)*(float *)(w + 0xC4), 32768.0);
        if (w[0xE3] & 4) {
            dst = (u16 *)(mdl + *(u32 *)(mdl + 8));
            src = *(u16 **)(w + 0xD0);
            for (i = 0; i < *(s16 *)(mdl + 0x12); i++) {
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
                src += 3;
                dst += 3;
            }
        } else {
            if (w[0xE3] & 1) {
                dst = (u16 *)(mdl + *(u32 *)(mdl + 8));
                px = *(float *)(w + 0x70);
                py = *(float *)(w + 0x74);
                pz = *(float *)(w + 0x78);
                ax = (int)px;
                ay = (int)py;
                az = (int)pz;
                mx = (int)*(float *)(k + 0x40);
                my = (int)*(float *)(k + 0x44);
                mz = (int)*(float *)(k + 0x48);
                src = *(u16 **)(w + 0xD0);
                d4 = *(u16 **)(w + 0xD4);
                d8 = *(u16 **)(w + 0xD8);
                for (i = 0; i < *(s16 *)(mdl + 0x12); i++) {
                    t = d4[i] + d8[i];
                    jx = (t + ax) * mx;
                    jy = (t + ay) * my;
                    jz = (t + az) * mz;
                    dst[0] = src[0] + (s32)(eff_sin_t[(jx >> 4) & 0xFFF] * *(float *)(k + 0x20));
                    dst[1] = src[1] + (s32)(eff_sin_t[(jy >> 4) & 0xFFF] * *(float *)(k + 0x24));
                    dst[2] = src[2] + (s32)(eff_sin_t[(jz >> 4) & 0xFFF] * *(float *)(k + 0x28));
                    src += 3;
                    dst += 3;
                }
                *(float *)(w + 0x70) = px + *(float *)(k + 0x30) * 256.0f;
                *(float *)(w + 0x74) = py + *(float *)(k + 0x34) * 256.0f;
                *(float *)(w + 0x78) = pz + *(float *)(k + 0x38) * 256.0f;
            }
            if (w[0xE3] & 2) {
                dst = (u16 *)(mdl + *(u32 *)(mdl + 8));
                px = *(float *)(w + 0x80);
                py = *(float *)(w + 0x84);
                pz = *(float *)(w + 0x88);
                ax = (int)px;
                ay = (int)py;
                az = (int)pz;
                mx = (int)*(float *)(k + 0x70);
                my = (int)*(float *)(k + 0x74);
                mz = (int)*(float *)(k + 0x78);
                src = *(u16 **)(w + 0xD0);
                d4 = *(u16 **)(w + 0xD4);
                for (i = 0; i < *(s16 *)(mdl + 0x12); i++) {
                    t = d4[i];
                    jx = (t + ax) * mx;
                    jy = (t + ay) * my;
                    jz = (t + az) * mz;
                    dst[0] = src[0] + (s32)(eff_sin_t[(jx >> 4) & 0xFFF] * *(float *)(k + 0x50));
                    dst[1] = src[1] + (s32)(eff_sin_t[(jy >> 4) & 0xFFF] * *(float *)(k + 0x54));
                    dst[2] = src[2] + (s32)(eff_sin_t[(jz >> 4) & 0xFFF] * *(float *)(k + 0x58));
                    src += 3;
                    dst += 3;
                }
                *(float *)(w + 0x80) = px + *(float *)(k + 0x60) * 256.0f;
                *(float *)(w + 0x84) = py + *(float *)(k + 0x64) * 256.0f;
                *(float *)(w + 0x88) = pz + *(float *)(k + 0x68) * 256.0f;
            }
        }
        if (k[0x81] != 0) {
            w[0xE0]++;
            if (w[0xE0] >= k[0x81]) {
                int anim = func_0019CFE0(k[0x80]);
                if (anim != 0) {
                    w[0xE0] = 0;
                    w[0xE1]++;
                    if (w[0xE1] >= w[0xE2]) {
                        w[0xE1] = 0;
                    }
                    func_0019D008(anim, w[0xE1]);
                }
            }
        }
    }
    func_00270CD8((void *)matA);
    box[0][0] = *(float *)(w + 0x90);
    box[0][1] = *(float *)(w + 0x94);
    box[0][2] = *(float *)(w + 0x98);
    box[0][3] = 1.0f;
    box[1][0] = *(float *)(w + 0xA0);
    box[1][1] = *(float *)(w + 0xA4);
    box[1][2] = *(float *)(w + 0xA8);
    box[1][3] = 1.0f;
    box[2][0] = *(float *)(w + 0x90);
    box[2][1] = *(float *)(w + 0x94);
    box[2][2] = *(float *)(w + 0xA8);
    box[2][3] = 1.0f;
    box[3][0] = *(float *)(w + 0xA0);
    box[3][1] = *(float *)(w + 0xA4);
    box[3][2] = *(float *)(w + 0x98);
    box[3][3] = 1.0f;
    rot[0] = *(float *)(w + 0x50) * 651.89862060546875f;
    rot[1] = *(float *)(w + 0x54) * 651.89862060546875f;
    rot[2] = *(float *)(w + 0x58) * 651.89862060546875f;
    rot[3] = 0.0f;
    VU0_SQC2(0, 0, trans);
    YANAGI_VEC_LENGTH(tmp, base + 0x10);
    len = tmp[0];
    scale[0] = len;
    YANAGI_VEC_LENGTH(tmp, base + 0x20);
    scale[1] = len;
    YANAGI_VEC_LENGTH(tmp, base + 0x30);
    scale[2] = len;
    scale[3] = 1.0f;
    stepx = *(float *)(w + 0xB0) * len;
    stepz = *(float *)(w + 0xB4) * len;
    if (k[0x90] == 0) {
        VU0_SQC2(0, 0, ofs);
    } else {
        func_002DCF48(matD, D_006A3970);
        VU0_KE_COPY_XYZW(ofs, &matD[12]);
        ofs[0] = (float)((double)ofs[0] - func_002E8D40((double)ofs[0], (double)stepx));
        ofs[2] = (float)((double)ofs[2] - func_002E8D40((double)ofs[2], (double)stepz));
    }
    MMI_MUL_COLOR(draw.col, base + (ctx->info->slot[0] + 0xA0), (u8 *)ppvMng + 0x70);
    if (draw.col[3] == 0) {
        return;
    }
    draw.flags = 4;
    if (k[0x84] != 0) {
        draw.flags |= 0x10;
    }
    if (k[0x85] != 0) {
        draw.flags &= ~0x10;
    }
    if (k[0x86] != 0) {
        draw.flags |= 0x200;
    }
    if (k[0x87] != 0) {
        draw.flags |= 0x8;
    }
    if (k[0x88] == 0) {
        draw.flags |= 0x20;
    }
    draw.x04 = D_00303550;
    if (k[0x82] == 0xFF) {
        draw.x08 = *(u16 *)(mdl + 0x16);
    } else {
        draw.x08 = *(u16 *)(k + 0x82);
    }
    draw.x24 = D_006A3B70;
    draw.x38 = *(u32 *)(base + 0x90);
    draw.x28 = D_006A3B30;
    draw.x10 = (s32)(*(float *)(w + 0xB8) * 65536.0f);
    nz = (s32)(*(float *)(k + 0x8C) / stepz + 1.0f);
    nx = (s32)(*(float *)(k + 0x8C) / stepx + 1.0f);
    draw.x14 = (s32)(*(float *)(w + 0xC4) * 65536.0f);
    draw.x3C = *(u32 *)(base + 0x94);
    draw.x0A = 0;
    draw.x0C = 0;
    draw.x1C = 0;
    draw.x20 = matE;
    draw.x44 = 0;
    draw.x2C = base + 0x10;
    draw.x30 = matF;
    draw.x40 = 0;
    pos[1] = pos[3] = 0.0f;
    for (i = -nz; i <= nz; i++) {
        for (ix = -nx; ix <= nx; ix++) {
            pos[2] = (float)i * stepz;
            pos[0] = (float)ix * stepx;
            YANAGI_VEC_LENGTH(tmp, pos);
            if (tmp[0] <= *(float *)(k + 0x8C)) {
                if (i == 0 && ix == 0 && k[0x89] == 0) {
                    continue;
                }
                if (k[0x85] != 0) {
                    if (ix < -1 || ix > 1 || i < -1 || i > 1) {
                        draw.flags &= ~0x2000;
                    } else {
                        draw.flags |= 0x2000;
                    }
                }
                if (w[0xE5] == 0) {
                    func_002DD128(matC);
                    matC[12] = *(float *)(w + 0x40) + ofs[0] + pos[0];
                    matC[13] = *(float *)(w + 0x44);
                    matC[14] = *(float *)(w + 0x48) + ofs[2] + pos[2];
                    op_rt_m_yxz(w, matC, rot, trans);
                    func_002DCE38(matF, w, base + 0x10);
                } else {
                    func_002DD128(matC);
                    matC[12] = ofs[0] + pos[0];
                    matC[14] = ofs[2] + pos[2];
                    func_002DD0C0(matG, w);
                    func_002DCE38(matG, matG, matC);
                    func_002DCE38(matF, matG, base + 0x10);
                }
                func_002DCE38(matF, D_006A3970, matF);
                func_002DCE38(matE, D_006A3A70, matF);
                func_002DCE38(matB, matA, matF);
                if (func_00270DD8((char *)matB, (char *)box, 4) == 0) {
                    draw.x34 = D_006A3BCC;
                    D_006A3BCC = op1_md_draw(mdl2, &draw);
                }
            }
        }
    }
}


int func_00274340(void)
{
    return D_00372FF4;
}

extern void *func_00197CF8(void);
extern void rcbgPSimCreateFromOMD(void *, void *, float);
extern void func_00198820(void *, s32);
extern void rcbgPSimAddNail(void *, s32, void *, s32);
extern void rcbgPSimAddDamp(void *, float);
extern void rcbgPSimAddGravity(void *, void *);
extern void rcbgPSimAddWind(void *, void *, void *, float);
extern void *func_00198860(void *);
extern void _274350_free(void *, void *, void *) __asm__("func_00267028");

typedef struct {
    u8 pad00[0x1C];
    void *mdl;
} Res274350;

typedef struct {
    void *p00;
    float f04;
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    void *p1C;
} Work274350;

s32 func_00274350(u8 *base, u8 *key, Work274350 *w)
{
    float v0[4] __attribute__((aligned(16)));
    float v1[4] __attribute__((aligned(16)));
    float v2[4] __attribute__((aligned(16)));
    s32 id = *(s32 *)(key + 4);
    void *mdl;
    register void *sim __asm__("$4");
    s32 n;
    s32 i;
    s32 *drawFlags;

    if (id == 0xFFFF) {
        return;
    }
    mdl = ((Res274350 *)D_006A3924->res)[id].mdl;
    if (mdl == 0) {
        return;
    }
    sim = func_00197CF8();
    w->p00 = sim;
    {
        register void *r0 __asm__("$3") = base + 0x10;
        VU0_LQC2(10, 0, r0);
        VU0_OP("vmul.xyz $vf10, $vf10, $vf10");
        VU0_OP("vmove.xyz $vf9, $vf10");
        VU0_OP("vaddx.y $vf9, $vf9, $vf9x");
        VU0_OP("vaddy.z $vf9, $vf9, $vf9y");
        VU0_OP("vsqrt Q, $vf9z");
        VU0_OP("vwaitq");
        VU0_OP("vaddq.x $vf10, $vf0, Q");
        VU0_SQC2(10, 0, v0);
    }
    rcbgPSimCreateFromOMD(sim, mdl, v0[0]);
    n = key[0x22];
    if (n >= 5) {
        n = 4;
    }
    func_00198820(w->p00, n);
    for (i = 0; i < n; i++) {
        T6_LtGrp *grp = 0;
        u32 *buf;
        s32 j;

        switch (i) {
        case 0:
            grp = &D_006A3924->grp[*(s16 *)(key + 0x7A)];
            break;
        case 1:
            grp = &D_006A3924->grp[*(s16 *)(key + 0x7C)];
            break;
        case 2:
            grp = &D_006A3924->grp[*(s16 *)(key + 0x7E)];
            break;
        case 3:
            grp = &D_006A3924->grp[*(s16 *)(key + 0x80)];
            break;
        }
        buf = (u32 *)pppMemAlloc(D_006A3924, D_006A3924->sub, grp->n * 4);
        if (buf == 0) {
            return 0;
        }
        for (j = 0; j < grp->n; j++) {
            buf[j] = grp->idx[j];
        }
        rcbgPSimAddNail(w->p00, i, buf, grp->n);
        _274350_free(D_006A3924, D_006A3924->sub, buf);
    }
    if (key[0x23] != 0) {
        rcbgPSimAddDamp(w->p00, *(float *)(key + 0x24));
    }
    if (key[0x28] != 0) {
        v0[0] = *(float *)(key + 0x30);
        v0[1] = *(float *)(key + 0x34);
        v0[2] = *(float *)(key + 0x38);
        *(u32 *)&v0[3] = 0;
        rcbgPSimAddGravity(w->p00, v0);
    }
    if (key[0x40] != 0) {
        v1[0] = *(float *)(key + 0x50);
        v1[1] = *(float *)(key + 0x54);
        v1[2] = *(float *)(key + 0x58);
        *(u32 *)&v1[3] = 0;
        v2[0] = *(float *)(key + 0x60);
        v2[1] = *(float *)(key + 0x64);
        v2[2] = *(float *)(key + 0x68);
        *(u32 *)&v2[3] = 0;
        rcbgPSimAddWind(w->p00, v1, v2, *(float *)(key + 0x70));
    }
    drawFlags = (s32 *)func_00198860(w->p00);
    *drawFlags = 4;
    if (key[0x74] != 0) {
        *drawFlags = 0x14;
    }
    if (key[0x75] != 0) {
        *drawFlags = (*drawFlags & ~0x10) | 0x2000;
    }
    if (key[0x76] != 0) {
        *drawFlags |= 0x200;
    }
    if (key[0x77] != 0) {
        *drawFlags |= 8;
    }
    if (key[0x78] == 0) {
        *drawFlags |= 0x20;
    }
    w->p1C = key;
    w->f04 = w->f08 = w->f0C = w->f10 = w->f14 = w->f18 = 0.0f;
    return 1;
}

void func_002746A8(char *base, ScriptCtx *ctx) {
    R6Wkw0w1C *w = SLOT_WORK(R6Wkw0w1C, base, ctx, 2);

    w->w1C = w->w0 = 0;
}

void func_002746C8(char *base, ScriptCtx *ctx)
{
    Wkf8fCf14f18 *w = SLOT_WORK(Wkf8fCf14f18, base, ctx, 2);

    w->f8 = w->fC = w->f14 = w->f18 = 0.0f;
}

void func_002746F0(char *base, ScriptCtx *ctx) {
    R6Ptr0 *w = SLOT_WORK(R6Ptr0, base, ctx, 2);

    if (w->p0 != 0) {
        func_00198318(w->p0);
        func_00197D38((int)w->p0);
        w->p0 = 0;
    }
}

/* op1_md_draw parameter block as this function fills it (same layout as Draw272A28). DEBT(FAKE): x34 is an integer and
 * x3C a pointer here; the field types decide which loads the scheduler may move across the stores. */
typedef struct {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 x04;
    /* 0x08 */ u16 x08;
    /* 0x0A */ u8 x0A;
    /* 0x0B */ u8 pad0B;
    /* 0x0C */ u32 x0C;
    /* 0x10 */ s32 x10;
    /* 0x14 */ s32 x14;
    /* 0x18 */ u8 col[4];
    /* 0x1C */ u32 x1C;
    /* 0x20 */ void *x20;
    /* 0x24 */ void *x24;
    /* 0x28 */ void *x28;
    /* 0x2C */ void *x2C;
    /* 0x30 */ void *x30;
    /* 0x34 */ u32 x34;
    /* 0x38 */ u32 x38;
    /* 0x3C */ void *x3C;
    /* 0x40 */ u32 x40;
    /* 0x44 */ void *x44;
} Draw274740;

/* DEBT(FAKE): the simulation handle read through a union (alias set 0), so that the load stays behind the stores */
typedef union {
    void *p;
    u32 u;
} Sim274740;

void func_00274740(char *base, u8 *k, ScriptCtx *ctx)
{
    float mat[16] __attribute__((aligned(16)));
    Work274350 *w;
    u8 *mdl;
    Draw274740 *draw;
    u32 bcc;
    u32 v90;
    void *sim;

    w = (Work274350 *)(base + (ctx->info->slot[2] + 0xA0));
    if (*(u32 *)(k + 4) == 0xFFFF) {
        return;
    }
    mdl = ((u8 ***)((u8 *)D_006A3924 + 0x20))[0][(*(u32 *)(k + 4) << 3) + 7];
    if (mdl == 0) {
        return;
    }
    if (w->p1C == 0) {
        if (func_00274350((u8 *)base, k, w) == 0) {
            return;
        }
    }
    if (D_006A3BC4 == 0) {
        if (*(u32 *)k == *(u32 *)(base + 0xC)) {
            w->f04 += *(float *)(k + 0x08);
            w->f08 += *(float *)(k + 0x0C);
            w->f0C += *(float *)(k + 0x10);
            w->f10 += *(float *)(k + 0x14);
            w->f14 += *(float *)(k + 0x18);
            w->f18 += *(float *)(k + 0x1C);
        }
        w->f08 += w->f0C;
        w->f04 += w->f08;
        w->f14 += w->f18;
        w->f10 += w->f14;
        w->f04 = (float)func_002E8D40((double)w->f04, 32768.0);
        w->f10 = (float)func_002E8D40((double)w->f10, 32768.0);
    }
    draw = (Draw274740 *)func_00198860(w->p00);
    MMI_MUL_COLOR(draw->col, base + (ctx->info->slot[0] + 0xA0), (u8 *)ppvMng + 0x70);
    if (draw->col[3] == 0) {
        return;
    }
    draw->x04 = D_00303550;
    if (k[0x20] == 0xFF) {
        draw->x08 = *(u16 *)(mdl + 0x16);
    } else {
        draw->x08 = *(u16 *)(k + 0x20);
    }
    draw->x0A = 0;
    draw->x0C = 0;
    draw->x10 = (s32)(w->f04 * 65536.0f);
    draw->x14 = (s32)(w->f10 * 65536.0f);
    if (k[0x75] != 0) {
        draw->x30 = mat;
        func_002DCE38(mat, D_006A39B0, base + 0x10);
    } else {
        draw->x30 = 0;
    }
    draw->x1C = 0;
    /* DEBT(ORDER): the two integer values are read before the stores (as arguments of an inline setter would be) */
    bcc = *(u32 *)&D_006A3BCC;
    v90 = *(u32 *)(base + 0x90);
    draw->x34 = bcc;
    draw->x38 = v90;
    draw->x3C = *(void **)(base + 0x94);
    draw->x2C = base + 0x10;
    sim = ((Sim274740 *)w)->p;
    draw->x44 = 0;
    draw->x40 = 0;
    draw->x20 = base + 0x50;
    draw->x24 = D_006A3B70;
    draw->x28 = D_006A3B30;
    func_00198690(sim);
    D_006A3BCC = op1_md_draw(mdl, draw);
}


void func_00274A30(char *m, void *k, void *buf, int a) {
    float *out = (float *)m;
    float *key = (float *)k;
    float *pos = (float *)buf;
    float *p1;
    float *p2;
    float f;
    s32 v;

    out[0] = pos[0] + func_002B3DB0(key[1]);
    out[1] = pos[1] + func_002B3DB0(key[1]);
    out[2] = pos[2] + func_002B3DB0(key[1]);
    out[3] = 1.0f;
    switch (a) {
    case 1:
        out[0] = pos[0] - key[1];
        break;
    case 2:
        out[0] = pos[0] + key[1];
        break;
    case 3:
        out[1] = pos[1] - key[1];
        break;
    case 4:
        out[1] = pos[1] + key[1];
        break;
    case 5:
        out[2] = pos[2] - key[1];
        break;
    case 6:
        out[2] = pos[2] + key[1];
        break;
    }
    p1 = out + 4;
    p2 = out + 8;
    out[4] = key[4];
    out[5] = key[5];
    out[6] = key[6];
    out[7] = 0.0f;
    func_00270E40(p1, key + 8, 0);
    VU0_LQC2(31, 0, p1);
    VU0_SQC2(31, 0, p2);
    func_002DCEC8(p2, p2);
    f = -(key[12] + func_002B3DB0(key[13]));
    MIPS_MFC1(v, f);
    VU0_LQC2(31, 0, p2);
    VU0_QMTC2_NI(30, v);
    VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
    VU0_SQC2(31, 0, p2);
}

int func_00274BC8(void *k, int *w)
{
    u32 *key = k; /* DEBT(TYPE): key record with the part count at 0x8 */
    u8 buf[16];
    char *m;
    u32 i;

    func_00275320(buf);
    m = pppMemAlloc(D_006A3924, D_006A3924->sub, key[2] * 0x30);
    w[1] = (int)m;
    if (m == 0) {
        return 0;
    }
    for (i = 0; i < key[2]; i++) {
        func_00274A30(m, k, buf, 0);
        m += 0x30;
    }
    w[0] = (int)k;
    return 1;
}

void func_00274C80(char *base, ScriptCtx *ctx) {
    Wkw0w4 *w = SLOT_WORK(Wkw0w4, base, ctx, 1);

    w->w4 = w->w0 = 0;
}

void func_00274CA0(char *base, ScriptCtx *ctx) {
    R6HeapRef2 *w = SLOT_WORK(R6HeapRef2, base, ctx, 1);

    if (w->p4 != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, w->p4);
        w->p4 = 0;
    }
}

void func_00274CE8(char *base, void *k, ScriptCtx *ctx)
{
    int *w = SLOT_WORK(int, base, ctx, 1);

    if (*w == 0 && func_00274BC8(k, w) == 0) {
        return;
    }
    func_00274D80(base, k, ctx);
    func_00274FB0(base, k, ctx);
}

typedef struct Yanagi4D80Key {
    u32 w00;
    float f04;
    u32 count;
} Yanagi4D80Key;

typedef struct Yanagi4D80Ent {
    float pos[4];
    float vel[4];
    float ofs[4];
} Yanagi4D80Ent;

void func_00274D80(char *base, void *k_raw, ScriptCtx *ctx)
{
    float center[4];
    float minv[4];
    float maxv[4];
    float tmp[4];
    Yanagi4D80Key *k = (Yanagi4D80Key *)k_raw;
    Yanagi4D80Ent *p;
    u32 i;
    float r;

    p = (Yanagi4D80Ent *)(SLOT_WORK(R6HeapRef2, base, ctx, 1)->p4);
    func_00275320(center);
    r = k->f04;
    minv[0] = center[0] - r;
    minv[1] = center[1] - r;
    minv[2] = center[2] - r;
    maxv[0] = center[0] + r;
    maxv[1] = center[1] + r;
    maxv[2] = center[2] + r;
    for (i = 0; i < k->count; i++, p++) {
        float *v1 = p->vel;
        register float *v2 __asm__("$3");
        VU0_LQC2(31, 0, p->pos);
        VU0_LQC2(30, 0, v1);
        VU0_OP("vadd.xyzw $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0, p->pos);
        v2 = p->ofs;
        VU0_LQC2(31, 0, p->pos);
        VU0_LQC2(30, 0, v2);
        VU0_OP("vadd.xyzw $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0, tmp);
        if (p->pos[0] < minv[0] && tmp[0] < minv[0]) {
            func_00274A30(p, k, center, 2);
        }
        if (p->pos[1] < minv[1] && tmp[1] < minv[1]) {
            func_00274A30(p, k, center, 4);
        }
        if (p->pos[2] < minv[2] && tmp[2] < minv[2]) {
            func_00274A30(p, k, center, 6);
        }
        if (p->pos[0] > maxv[0] && tmp[0] > maxv[0]) {
            func_00274A30(p, k, center, 1);
        }
        if (p->pos[1] > maxv[1] && tmp[1] > maxv[1]) {
            func_00274A30(p, k, center, 3);
        }
        if (p->pos[2] > maxv[2] && tmp[2] > maxv[2]) {
            func_00274A30(p, k, center, 5);
        }
    }
}

void func_002DCFD8(void *dst, void *src, float s);
int func_002DD9B0(void *v);

void func_00274FB0(char *base, void *k_raw, ScriptCtx *ctx)
{
    float v0[4];
    float v1[4];
    float col[4];
    s32 iv4[4];
    s32 iv0[4];
    struct W3Whole m1;
    struct W3Whole m2;
    PrcPacket_Yanagi pkt;
    Yanagi4D80Key *k = (Yanagi4D80Key *)k_raw;
    Yanagi4D80Ent *p;
    s16 *c;
    QWunion_Yanagi *q;
    u32 i;

    pkt.base = (QWunion_Yanagi *)D_006A3BCC;
    q = pkt.ptr = pkt.base + 1;
    p = (Yanagi4D80Ent *)(SLOT_WORK(R6HeapRef2, base, ctx, 1)->p4);
    c = SLOT_WORK(s16, base, ctx, 0);
    pkt.size = 0x7FFFFFFF;
    func_00270CD8(&m1);
    func_002DCE38(&m1, &m1, D_006A3970);
    func_002DCE38(&m2, D_006A3A70, D_006A3970);
    col[0] = (c[0] * *(u16 *)((u8 *)ppvMng + 0x70)) >> 19;
    col[1] = (c[1] * *(u16 *)((u8 *)ppvMng + 0x72)) >> 19;
    col[2] = (c[2] * *(u16 *)((u8 *)ppvMng + 0x74)) >> 19;
    col[3] = (c[3] * *(u16 *)((u8 *)ppvMng + 0x76)) >> 19;
    q->d[0] = 0x1000000000000001ULL;
    q->d[1] = 0xE;
    q++;
    q->d[0] = 0x44;
    q->d[1] = 0x42;
    q++;
    for (i = 0; i < k->count; i++, p++) {
        float *ofs;
        VU0_LQC2(31, 0, p->pos);
        VU0_SQC2(31, 0, v0);
        ofs = p->ofs;
        VU0_LQC2(31, 0, p->pos);
        VU0_LQC2(30, 0, ofs);
        VU0_OP("vadd.xyzw $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0, v1);
        if (func_00270DD8((char *)&m1, (char *)v0, 2) == 0) {
            func_002DCE08(v0, &m2, v0);
            func_002DCFD8(v0, v0, v0[3]);
            func_002DCE08(v1, &m2, v1);
            func_002DCFD8(v1, v1, v1[3]);
            if (func_002DD9B0(v0) == 0 && func_002DD9B0(v1) == 0) {
                s32 *p4 = iv4;
                s32 *p0;
                q->d[0] = 0x4024C00000000001ULL;
                q->d[1] = 0x5151;
                q++;
                q->w[0] = (s32)col[0];
                q->w[1] = (s32)col[1];
                q->w[2] = (s32)col[2];
                q->w[3] = (s32)col[3];
                q++;
                VU0_LQC2(31, 0, v0);
                VU0_OP("vftoi4.xyzw $vf31, $vf31");
                VU0_SQC2(31, 0, p4);
                p0 = iv0;
                VU0_LQC2(31, 0, v0);
                VU0_OP("vftoi0.xyzw $vf31, $vf31");
                VU0_SQC2(31, 0, p0);
                q->w[0] = iv4[0];
                q->w[1] = iv4[1];
                q->w[2] = iv0[2];
                q->w[3] = 0;
                q++;
                q->w[0] = (s32)col[0];
                q->w[1] = (s32)col[1];
                q->w[2] = (s32)col[2];
                q->w[3] = 0;
                q++;
                VU0_LQC2(31, 0, v1);
                VU0_OP("vftoi4.xyzw $vf31, $vf31");
                VU0_SQC2(31, 0, p4);
                VU0_LQC2(31, 0, v1);
                VU0_OP("vftoi0.xyzw $vf31, $vf31");
                VU0_SQC2(31, 0, p0);
                q->w[0] = iv4[0];
                q->w[1] = iv4[1];
                q->w[2] = iv0[2];
                q->w[3] = 0;
                q++;
            }
        }
    }
    pkt.ptr = q;
    prcPacketDataClose(&pkt);
    D_006A3BCC = (u8 *)(++pkt.ptr);
    func_00270C78((int *)&pkt);
}

extern void func_002DCF48(void *dst, void *src);

void func_00275320(void *buf) {
    struct {
        char pad[0x30];
        u_long128 v;
    } t;

    func_002DCF48(&t, D_006A3970);
    VU0_LQC2(31, 0, &t.v);
    VU0_SQC2(31, 0, buf);
}

int func_00275360(int a0, int *p) /* DEBT(TYPE): no value, but func_00275388 returns its result */
{
    *p = a0;
}

void func_00275368(int base, ScriptCtx *ctx)
{
    ScriptWorkA0 *w = (ScriptWorkA0 *)(ctx->info->slot[1] + base); /* DEBT(CAST): script memory base arrives as an int */

    w->wA0 = 0;
}

void func_00275380(void) {
}

int func_00275388(char *base, int ev, ScriptCtx *ctx) /* DEBT(TYPE): returns func_00275360() (no value) */
{
    int *w = SLOT_WORK(int, base, ctx, 1);

    if (*w == 0) {
        return func_00275360(ev, w);
    }
}

/* DEBT(CAST) */
void func_002753C8(void *a0, void *a1) {
    u8 *arg0 = (u8 *)a0;
    u8 *arg1 = (u8 *)a1;
    u8 *s2;
    void *s1;
    float f0;
    u32 v0_u;

    if (*(s32 *)(arg0 + 4) != 0xFFFF) {
        s2 = *(u8 **)((*(s32 *)(arg0 + 4) << 5) + *(s32 *)((u8 *)D_006A3924 + 0x20) + 0x1C);
        if (s2 == 0) {
            return;
        }
        func_002DD128(arg1);
        VU0_SQC2(0, 0, arg1 + 0x40);
        VU0_SQC2(0, 0, arg1 + 0x50);
        VU0_SQC2(0, 0, arg1 + 0x60);
        f0 = 0.0f;
        *(u8 **)(arg1 + 0x88) = arg0;
        *(float *)(arg1 + 0x84) = f0;
        *(float *)(arg1 + 0x80) = f0;
        *(float *)(arg1 + 0x7C) = f0;
        *(float *)(arg1 + 0x78) = f0;
        *(float *)(arg1 + 0x74) = f0;
        *(float *)(arg1 + 0x70) = f0;
        v0_u = *(u8 *)(arg0 + 0x21);
        *(u8 *)(arg1 + 0x8E) = 0;
        *(u8 *)(arg1 + 0x8C) = v0_u;
        *(u8 *)(arg1 + 0x8D) = 0;
        s1 = (void *)func_0019CFE0(*(u8 *)(arg0 + 0x20));
        if (s1 != 0) {
            func_0019D030(s1, *(unsigned long *)(s2 + *(s32 *)(s2 + 4) + 8));
            *(s8 *)(arg1 + 0x8E) = *(s8 *)(arg1 + 0x8D) = func_0019D010(s1);
        }
        *(u8 *)(arg1 + 0x8F) = 0;
    }
}

void func_002754B8(int base, ScriptCtx *ctx)
{
    ScriptWork128 *w = (ScriptWork128 *)(ctx->info->slot[2] + base); /* DEBT(CAST): see func_00275368 */

    w->w128 = 0;
}

void func_002754D0(char *base, ScriptCtx *ctx)
{
    Wkf74f78f80f84 *w = SLOT_WORK(Wkf74f78f80f84, base, ctx, 2);

    w->f74 = w->f78 = w->f80 = w->f84 = 0.0f;
}

void func_002754F8(void) {
}

extern void func_002DCF48(void *, void *);
extern void op_rt_m_yxz(void *, void *, void *, void *);
extern u8 D_006A3970[];
extern u8 D_006A3A70[];

#define MUL_COL_275500(dst_p, src_p, mng_p) { \
        void *_s = (src_p); \
        void *_m = (mng_p); \
        void *_d = (dst_p); \
        __asm__ volatile("ld $8, 0(%0)" : : "r"(_s), "r"(_m), "r"(_d) : "$8", "memory"); \
        __asm__ volatile("ld $9, 0(%0)" : : "r"(_m), "r"(_s) : "$9", "memory"); \
        __asm__ volatile("pextlh $8, $0, $8" : : : "$8"); \
        __asm__ volatile("pextlh $9, $0, $9" : : : "$9"); \
        __asm__ volatile("pmulth $8, $8, $9" : : : "$8"); \
        __asm__ volatile("psrlw $8, $8, 19" : : : "$8"); \
        __asm__ volatile("ppach $8, $0, $8" : : : "$8"); \
        __asm__ volatile("ppacb $8, $0, $8" : : : "$8"); \
        __asm__ volatile("sw $8, 0(%0)" : : "r"(_d), "r"(_s), "r"(_m) : "memory"); \
    }

#define VU0_LEN_275500(src, tmp) \
    do { \
        VU0_LQC2(10, 0, src); \
        VU0_OP("vmul.xyz $vf10, $vf10, $vf10"); \
        VU0_OP("vmove.xyz $vf9, $vf10"); \
        VU0_OP("vaddx.y $vf9, $vf9, $vf9x"); \
        VU0_OP("vaddy.z $vf9, $vf9, $vf9y"); \
        VU0_OP("vsqrt Q, $vf9z"); \
        VU0_OP("vwaitq"); \
        VU0_OP("vaddq.x $vf10, $vf0, Q"); \
        VU0_SQC2(10, 0, tmp); \
    } while (0)

void func_00275500(char *base, void *k, ScriptCtx *ctx)
{
    Draw272A28 draw;
    float rot[4] __attribute__((aligned(16)));
    float trans[4] __attribute__((aligned(16)));
    float scale[4] __attribute__((aligned(16)));
    float matA[16] __attribute__((aligned(16)));
    float matB[16] __attribute__((aligned(16)));
    float tmp[4] __attribute__((aligned(16)));
    float matC[16] __attribute__((aligned(16)));
    float matD[16] __attribute__((aligned(16)));
    u8 *w;
    register u8 *mdl __asm__("$22");
    register char *b10 __asm__("$21");
    register float *tmp_p __asm__("$4");
    register float len __asm__("$f0");

    w = (u8 *)(base + (ctx->info->slot[2] + 0xA0));
    if (*(u32 *)((u8 *)k + 4) == 0xFFFF) {
        return;
    }
    mdl = ((u8 ***)((u8 *)D_006A3924 + 0x20))[0][(*(u32 *)((u8 *)k + 4) << 3) + 7];
    if (mdl == 0) {
        return;
    }
    if (*(u32 *)(w + 0x88) == 0) {
        func_002753C8(k, w);
    }
    if (D_006A3BC4 == 0) {
        if (w[0x8F] == 0) {
            if (*(u32 *)k == *(u32 *)(base + 0xC)) {
                *(float *)(w + 0x70) += *(float *)((u8 *)k + 0x08);
                *(float *)(w + 0x74) += *(float *)((u8 *)k + 0x0C);
                *(float *)(w + 0x78) += *(float *)((u8 *)k + 0x10);
                *(float *)(w + 0x7C) += *(float *)((u8 *)k + 0x14);
                *(float *)(w + 0x80) += *(float *)((u8 *)k + 0x18);
                *(float *)(w + 0x84) += *(float *)((u8 *)k + 0x1C);
            }
            *(float *)(w + 0x74) += *(float *)(w + 0x78);
            *(float *)(w + 0x70) += *(float *)(w + 0x74);
            *(float *)(w + 0x80) += *(float *)(w + 0x84);
            *(float *)(w + 0x7C) += *(float *)(w + 0x80);
        } else {
            *(float *)(w + 0x70) += *(float *)(w + 0x60);
            *(float *)(w + 0x7C) += *(float *)(w + 0x64);
        }
        *(float *)(w + 0x70) = (float)func_002E8D40((double)*(float *)(w + 0x70), 32768.0);
        *(float *)(w + 0x7C) = (float)func_002E8D40((double)*(float *)(w + 0x7C), 32768.0);
        if (((u8 *)k)[0x21] != 0) {
            w[0x8C]++;
            if (w[0x8C] >= ((u8 *)k)[0x21]) {
                int anim = func_0019CFE0(((u8 *)k)[0x20]);
                if (anim != 0) {
                    w[0x8C] = 0;
                    w[0x8D]++;
                    if (w[0x8D] >= w[0x8E]) {
                        w[0x8D] = 0;
                    }
                    func_0019D008(anim, w[0x8D]);
                }
            }
        }
    }
    rot[0] = *(float *)(w + 0x50) * 651.89862060546875f;
    rot[1] = *(float *)(w + 0x54) * 651.89862060546875f;
    rot[2] = *(float *)(w + 0x58) * 651.89862060546875f;
    rot[3] = 0.0f;
    VU0_SQC2(0, 0, trans);
    b10 = base + 0x10;
    __asm__ volatile("" : "+r"(b10));
    tmp_p = tmp;
    __asm__ volatile("" : "+r"(tmp_p));
    VU0_LEN_275500(b10, tmp_p);
    len = tmp[0];
    {
        register char *b20 __asm__("$3") = base + 0x20;
        __asm__ volatile("" : "+r"(b20));
        scale[0] = len;
        VU0_LEN_275500(b20, tmp_p);
    }
    scale[1] = len;
    {
        register char *b30 __asm__("$3") = base + 0x30;
        __asm__ volatile("" : "+r"(b30));
        VU0_LEN_275500(b30, tmp_p);
    }
    {
        register float one __asm__("$f1") = 1.0f;
        __asm__ volatile("" : "+f"(one));
        scale[2] = len;
        scale[3] = one;
    }
    func_002DD128(matA);
    MUL_COL_275500(draw.col, base + (ctx->info->slot[0] + 0xA0), (u8 *)ppvMng + 0x70);
    if (draw.col[3] == 0) {
        return;
    }
    draw.flags = 0;
    if (((u8 *)k)[0x29] & 2) {
        draw.flags = 4;
    } else if (((u8 *)k)[0x29] & 1) {
        draw.flags = 0x80;
    }
    if (((u8 *)k)[0x24] != 0) {
        draw.flags |= 0x10;
    }
    if (((u8 *)k)[0x25] != 0) {
        draw.flags = (draw.flags & ~0x10) | 0x2000;
    }
    if (((u8 *)k)[0x26] != 0) {
        draw.flags |= 0x200;
    }
    if (((u8 *)k)[0x27] != 0) {
        draw.flags |= 0x8;
    }
    if (((u8 *)k)[0x28] == 0) {
        draw.flags |= 0x20;
    }
    draw.x04 = D_00303550;
    if (((u8 *)k)[0x22] == 0xFF) {
        draw.x08 = *(u16 *)(mdl + 0x16);
    } else {
        draw.x08 = *(u16 *)((u8 *)k + 0x22);
    }
    draw.x28 = D_006A3B30;
    {
        register u32 s90 __asm__("$5") = *(u32 *)(base + 0x90);
        draw.x38 = s90;
    }
    draw.x24 = D_006A3B70;
    draw.x3C = *(u32 *)(base + 0x94);
    draw.x10 = (s32)(*(float *)(w + 0x70) * 65536.0f);
    draw.x0A = 0;
    draw.x14 = (s32)(*(float *)(w + 0x7C) * 65536.0f);
    draw.x0C = 0;
    draw.x1C = 0;
    draw.x20 = matC;
    draw.x44 = 0;
    draw.x2C = b10;
    draw.x30 = matD;
    draw.x40 = 0;
    func_002DCF48(matB, D_006A3970);
    matA[12] = matB[12] + *(float *)(w + 0x40);
    matA[13] = matB[13] + *(float *)(w + 0x44);
    matA[14] = matB[14] + *(float *)(w + 0x48);
    op_rt_m_yxz(w, matA, rot, trans);
    func_002DCE38(matD, w, b10);
    func_002DCE38(matD, D_006A3970, matD);
    func_002DCE38(matC, D_006A3A70, matD);
    draw.x34 = D_006A3BCC;
    D_006A3BCC = op1_md_draw(mdl, &draw);
}

int func_00275A68(T6_PObj *o, T6_PKey *k, ScriptCtx *ctx)
{
    T6_PSysB *s = SLOT_WORK(T6_PSysB, o, ctx, 0);

    s->parts = pppMemAlloc(D_006A3924, D_006A3924->sub, k->count * 0xA0);
    if (s->parts == 0) {
        return 0;
    }
    func_002EF0D0(s->parts, 0, k->count * 0xA0);
    s->rec = pppMemAlloc(D_006A3924, D_006A3924->sub, s->nrec * 8);
    if (s->rec == 0) {
        return 0;
    }
    func_002EF0D0(s->rec, 0, s->nrec * 8);
    return 1;
}

void func_00275B30(T6_PObj *o, ScriptCtx *ctx)
{
    T6_PLife *life = *o->life;
    T6_PSysB *s = SLOT_WORK(T6_PSysB, o, ctx, 0);

    func_002DD128(s);
    s->w44 = 0;
    s->w48 = 0;
    s->parts = 0;
    s->rec = 0;
    s->nrec = (life->len - life->start) / 4096 + 1;
    s->done = 0;
}

void func_00275BB8(char *base, ScriptCtx *ctx)
{
    Wkp40p4C *w = SLOT_WORK(Wkp40p4C, base, ctx, 0);

    if (w->p40 != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, w->p40);
        w->p40 = 0;
    }
    if (w->p4C != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, w->p4C);
        w->p4C = 0;
    }
}

void func_00275F00(T6_PObj *o, T6_PKey *k, ScriptCtx *ctx);
void func_00276C38(PtEmitterB *e, PtOwnerB *o);

void func_00275C20(T6_PObj *o, T6_PKey *k, ScriptCtx *ctx)
{
    T6_PLife *life = *o->life;
    T6_PSysB *s = SLOT_WORK(T6_PSysB, o, ctx, 0);
    T6_PRec *src;
    Particle *p;
    int t;
    int i;
    int n;

    if (k->id == 0xFFFF) {
        return;
    }
    if (D_006A3924->tbl[k->id] == 0) {
        return;
    }
    if (s->parts == 0 && !func_00275A68(o, k, ctx)) {
        return;
    }
    t = o->t;
    n = t / 4096;
    if (s->done == 0 && n < s->nrec) {
        src = SLOT_WORK(T6_PRec, o, ctx, 1);
        s->rec[n].h[0] = src->h[0];
        s->rec[n].h[1] = src->h[1];
        s->rec[n].h[2] = src->h[2];
        s->rec[n].h[3] = src->h[3];
    }
    if (t >= life->len - 0x1000) {
        p = s->parts;
        n = k->count;
        for (i = 0; i < n; i++, p++) {
            if (p->flags & 1) {
                break;
            }
        }
        if (i < n) {
            o->t = t - 0x1000;
        }
        s->done = 1;
    }
    if (D_006A3BC4 == 0) {
        if (ppvMng->b1D == 0) {
            func_00275F00(o, k, ctx);
        }
        func_00276008(o, k, ctx, s);
        func_00276C38(k, s);
    }
}

/* DEBT(CAST) */ /* DEBT(FAKE) */
void func_00275DF0(void *arg0, void *arg1, void *arg2) {
    u8 *s0 = (u8 *)arg0;
    u8 *s1 = (u8 *)arg1;
    register float f1 __asm__("$f1");
    register float f0 __asm__("$f0");
    register s32 z __asm__("$0");
    register void *a0 __asm__("$4");
    register void *a1 __asm__("$5");
    register s32 a2 __asm__("$6");

    *(s16 *)(s0 + 4) = 0;
    *(s16 *)(s0 + 6) = 0;
    *(s32 *)(s0 + 8) = 0;
    *(s32 *)(s0 + 0) |= 1;
    VU0_SQC2(0, 0, s0 + 0x10);

    f1 = *(float *)(s1 + 0x30);
    a0 = s0 + 0x20;
    a1 = s1 + 0x40;
    a2 = 0;
    *(float *)(s0 + 0x20) = f1;
    f0 = *(float *)(s1 + 0x34);
    *(float *)(s0 + 0x24) = f0;
    f1 = *(float *)(s1 + 0x38);
    __asm__("" : "=r"(z) : "f"(f1), "r"(a0), "r"(a1), "r"(a2));
    *(s32 *)(s0 + 0x2C) = z;
    __asm__ volatile("" : "+f"(f1) : : "memory");
    *(float *)(s0 + 0x28) = f1;
    func_00270E40((float *)a0, (float *)a1, a2);

    f1 = *(float *)(s1 + 0x60);
    a0 = s0 + 0x30;
    a1 = s1 + 0x70;
    a2 = 0;
    *(float *)(s0 + 0x30) = f1;
    f0 = *(float *)(s1 + 0x64);
    *(float *)(s0 + 0x34) = f0;
    f1 = *(float *)(s1 + 0x68);
    __asm__("" : "=r"(z) : "f"(f1), "r"(a0), "r"(a1), "r"(a2));
    *(s32 *)(s0 + 0x3C) = z;
    __asm__ volatile("" : "+f"(f1) : : "memory");
    *(float *)(s0 + 0x38) = f1;
    func_00270EE8((float *)a0, (float *)a1, a2);

    f1 = *(float *)(s1 + 0x80);
    a0 = s0 + 0x50;
    *(float *)(s0 + 0x40) = f1;
    f0 = *(float *)(s1 + 0x84);
    *(float *)(s0 + 0x44) = f0;
    f1 = *(float *)(s1 + 0x88);
    __asm__("" : "=r"(z) : "f"(f1), "r"(a0));
    *(s32 *)(s0 + 0x4C) = z;
    __asm__ volatile("" : "+f"(f1) : : "memory");
    *(float *)(s0 + 0x48) = f1;
    VU0_SQC2(0, 0, a0);
    func_00270E40((float *)a0, (float *)(s1 + 0xA0), 0);

    func_002DD128(s0 + 0x60);
    op_rot_m_z((void *)(s0 + 0x60), (void *)(s0 + 0x60), (*(float *)(s0 + 0x58) * 4096.0f) / 360.0f);
}

/* DEBT(CAST) */ /* DEBT(FAKE) */
void func_00275F00(T6_PObj *o, T6_PKey *k, ScriptCtx *ctx) {
    u8 *arg0 = (u8 *)o;
    u8 *arg1 = (u8 *)k;
    u8 *arg2 = (u8 *)ctx;
    u8 sp[0x40];
    u8 *s1;
    u8 *s0;
    s32 i;
    register s32 v0 __asm__("$2");

    s1 = arg0 + (**(s32 **)(arg2 + 0xC) + 0xA0);
    v0 = *(s32 *)(s1 + 0x44);
    if (v0 == 0) {
        func_002DCF48(sp, D_006A3970);
        for (i = 0; i < *(u8 *)(arg1 + 0xB0); i++) {
            s0 = *(u8 **)(s1 + 0x40) + *(s32 *)(s1 + 0x48) * 0xA0;
            func_00275DF0(s0, arg1, s1);
            s0 += 0x10;
            VU0_LQC2(31, 0, sp + 0x30);
            VU0_SQC2(31, 0, s0);
            func_00270E40((float *)s0, (float *)(arg1 + 0x10), *(u8 *)(arg1 + 0x20));
            *(u32 *)(s1 + 0x48) += 1;
            if (*(u32 *)(s1 + 0x48) >= *(u32 *)(arg1 + 8)) {
                *(u32 *)(s1 + 0x48) = 0;
            }
        }
        v0 = *(u8 *)(arg1 + 0xB1);
    }
    *(s32 *)(s1 + 0x44) = v0 - 1;
    __asm__ volatile("" : : : "memory");
}

typedef struct {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 flags;
    /* 0x04 */ u8 col[4];
    /* 0x08 */ u64 unk08;
    /* 0x10 */ void *mtx;
    /* 0x14 */ u8 *pkt;
    /* 0x18 */ u8 unk18;
    /* 0x1C */ void *mtx2;
    /* 0x20 */ u32 pad20[4];
} Pkt276008;

#define k ((u8 *)k_)
void func_00276008(T6_PObj *o, T6_PKey *k_, ScriptCtx *ctx, T6_PSysB *s_)
{
    Pkt276008 pkt;
    float m30[4][4] __attribute__((aligned(16)));
    float m70[4][4] __attribute__((aligned(16)));
    float mB0[4][4] __attribute__((aligned(16)));
    float mF0[4][4] __attribute__((aligned(16)));
    float m130[4][4] __attribute__((aligned(16)));
    float m170[4][4] __attribute__((aligned(16)));
    float m1B0[4][4] __attribute__((aligned(16)));
    float m1F0[4][4] __attribute__((aligned(16)));
    u8 *s = (u8 *)s_;
    u8 **entry;
    u8 *shape;
    u8 *data;
    u8 *part;
    float *w;
    s32 n;
    s32 i;
    float zero;

    if (*(u32 *)(k + 4) == 0xFFFF) {
        return;
    }
    entry = *(u8 ***)((u8 *)D_006A3924 + 0x24) + *(u32 *)(k + 4);
    pkt.flags = 0;
    if (k[0xB2] != 0) {
        pkt.flags = 0x800;
    }
    if (k[0xB3] != 0) {
        pkt.flags |= 0x400;
    }
    if (k[0xB4] != 0) {
        pkt.mtx2 = m70;
    } else {
        pkt.mtx2 = 0;
    }
    pkt.unk18 = 0;
    data = *entry;
    zero = 0.0f;
    pkt.unk08 = 0;
    pkt.mtx = m30;
    func_002DD0C0(mF0, D_006A3970);
    mF0[3][2] = zero;
    mF0[3][1] = zero;
    mF0[3][0] = zero;
    func_002DCF48(mF0, mF0);
    func_002DD0C0(m170, D_006A3930);
    func_002DCEC8(m170[0], m170[0]);
    func_002DCEC8(m170[1], m170[1]);
    func_002DCEC8(m170[2], m170[2]);
    m170[3][2] = zero;
    m170[3][1] = zero;
    m170[3][0] = zero;
    func_002DCF48(m170, m170);
    func_002DCE38(mF0, m170, mF0);
    func_002DD128(m170);
    if (*(float *)(k + 0xD0) != zero || *(float *)(k + 0xD4) != zero || *(float *)(k + 0xD8) != zero) {
        m170[0][0] = *(float *)(k + 0xD0);
        m170[1][1] = *(float *)(k + 0xD4);
        m170[2][2] = *(float *)(k + 0xD8);
    } else {
        m170[2][2] = 1.0f;
        m170[1][1] = 1.0f;
        m170[0][0] = 1.0f;
    }
    m170[3][0] = *(float *)(k + 0xC0);
    m170[3][1] = *(float *)(k + 0xC4);
    m170[3][2] = *(float *)(k + 0xC8);
    func_002DD128(m130);
    VU0_MUL_MATRIX(m1B0, D_006A3A70, D_006A3970);
    VU0_MUL_MATRIX(m1F0, m1B0, D_006A3930);
    part = *(u8 **)(s + 0x40);
    w = (float *)((u8 *)o + (ctx->info->slot[2] + 0xA0));
    n = *(s32 *)(k + 8);
    for (i = 0; i < n; i++, part += 0xA0) {
        if (*(u32 *)part & 1) {
            /* DEBT(CAST): keys[h6].ofs of the shape header at +0x10; the integer sum keeps the index first */
            shape = data + *(s16 *)(((*(u16 *)(part + 6) << 3) + (s32)data) + 0x10);
            MMI_MUL_COLOR(pkt.col, *(u8 **)(s + 0x4C) + (*(s32 *)(part + 8) << 3), (u8 *)ppvMng + 0x70);
            func_002DD128(mB0);
            mB0[0][0] = *(float *)(part + 0x30);
            mB0[1][1] = *(float *)(part + 0x34);
            mB0[2][2] = *(float *)(part + 0x38);
            VU0_MUL_MATRIX(mB0, part + 0x60, mB0);
            m130[3][0] = *(float *)(part + 0x10) + w[0];
            m130[3][1] = *(float *)(part + 0x14) + w[1];
            m130[3][2] = *(float *)(part + 0x18) + w[2];
            VU0_MUL_MATRIX(m30, mF0, mB0);
            VU0_MUL_MATRIX(m30, m130, m30);
            VU0_MUL_MATRIX(m30, m1F0, m30);
            if (k[0xB4] != 0) {
                VU0_MUL_MATRIX(m70, mF0, mB0);
                switch (k[0xE0]) {
                case 0:
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, m1F0, m70);
                    break;
                case 1:
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, D_006A3930, m70);
                    VU0_MUL_MATRIX(m70, D_006A3970, m70);
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, D_006A3A70, m70);
                    break;
                case 2:
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, D_006A3930, m70);
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, m1B0, m70);
                    break;
                }
            }
            pkt.pkt = D_006A3BCC;
            D_006A3BCC = (u8 *)func_002CD590(shape, &pkt);
        }
    }
}
#undef k


void func_00276C38(PtEmitterB *e, PtOwnerB *o)
{
    PtAnim *anim = D_006A3924->tbl[e->id];
    Particle *p = o->parts;
    PtKey *k;
    int i;
    u16 f;
    int n = e->count;

    for (i = 0; i < n; i++, p++) {
        if (p->flags & 1) {
            p->age++;
            k = &anim->keys[p->frame];
            if (p->age >= o->nrec) {
                p->flags &= ~1;
            }
            p->vel.x += e->velB.x;
            p->vel.y += e->velB.y;
            p->vel.z += e->velB.z;
            func_002DD020(&p->v10, &p->v10, &p->vel);
            p->acc.x += e->accB.x;
            p->acc.y += e->accB.y;
            p->acc.z += e->accB.z;
            p->pos.x += p->acc.x;
            p->pos.y += p->acc.y;
            p->pos.z += p->acc.z;
            p->time += e->speed.h;
            if (p->time >= k->dur) {
                p->time -= k->dur;
                f = p->frame;
                if (++p->frame >= anim->frames) {
                    if (k->flags & 0x80) {
                        p->frame = 0;
                    } else {
                        p->frame = f;
                    }
                    p->time = 0;
                }
            }
        }
    }
}
