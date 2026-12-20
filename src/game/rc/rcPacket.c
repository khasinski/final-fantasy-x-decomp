/* tu_146 0x18fce0-0x190e38: medium; rcPacket (config/tu_map.tsv) */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"
#include "vu0.h"

void func_0018FCE0(R2Pkt *b) {
    b->cur = 0;
    b->base = 0;
}

void func_0018FCF0(int *p, int v) {
    p[1] = v;
    p[0] = v;
}

void func_0018FD00(void **p) {
    if (*p != 0) {
        func_0018FC10(*p);
        *p = 0;
    }
}

void func_0018FD38(void **p, int size) {
    *p = _rcAlloc(size, D_0056D5F0, 0x39);
}

void func_0018FD70(R2Pkt *a, R2Pkt *b) {
    R2Qw *q = b->cur;

    a->base = q;
    a->cur = q + 1;
}

void func_0018FD88(R2Pkt *b, void *p) {
    b->base = p;
    b->cur = (R2Qw *)p + 1;
}

void func_0018FD98(R2Pkt *a, R2Pkt *b) {
    func_0018FDD0(a);
    b->cur = a->cur;
}

int func_0018FDD0(R2Pkt *b)
{
    u32 qwc;

    b->cur->d.lo = 0x1000000000008000UL;
    b->cur->d.hi = 0;
    b->cur++;
    qwc = (((u32)b->cur - (u32)b->base) >> 4) - 1;
    b->base->q = 0;
    b->base->w[0] = qwc | 0x70000000;
    return qwc;
}

void func_0018FE28(R2Pkt *b) {
    DmaChannel *p = func_002DB6D8(2);

    func_002F8660(0);
    func_002DBA28(p, b->base);
    func_002DBF78(p, 0, 0);
}

void func_0018FE80(R2Pkt *pkt, float *col, float cx, float cy, float w, float h)
{
    R2Qw *cur = pkt->cur;
    float ftmp[4];
    s32 itmp[4];
    s32 *ip = itmp;
    float hh;
    float hw;
    float x0, y0, x1, y1;
    u64 prim;

    cur->d.lo = 0x1000000000000001UL;
    cur->d.hi = 1;
    cur++;
    w *= 0.5f;
    cur->w[0] = (s32)col[0];
    h *= 0.5f;
    cur->w[1] = (s32)col[1];
    cur->w[2] = (s32)col[2];
    cur->w[3] = (s32)col[3];
    cur++;
    {
        float x1 = cx + w;
        float y1 = cy + h;
        cx -= w;
        cy -= h;
        ftmp[0] = cx;
        ftmp[1] = cy;
        ftmp[2] = x1;
        ftmp[3] = y1;
    }
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "vftoi4.xyzw $vf31, $vf31\n"
                     "sqc2     $vf31, 0(%1)"
                     :
                     : "r"(ftmp), "r"(ip)
                     : "memory");
    prim = ((s32)col[3] != 0x80) ? 0x44 : 0xC4;
    cur->d.hi = 5;
    cur->d.lo = 0x1000400000000004UL | (prim << 47);
    cur++;
    cur->w[0] = itmp[0];
    cur->w[1] = itmp[1];
    cur->w[2] = 0;
    cur->w[3] = 0;
    cur++;
    cur->w[0] = itmp[2];
    cur->w[1] = itmp[1];
    cur->w[2] = 0;
    cur->w[3] = 0;
    cur++;
    cur->w[0] = itmp[0];
    cur->w[1] = itmp[3];
    cur->w[2] = 0;
    cur->w[3] = 0;
    cur++;
    cur->w[0] = itmp[2];
    cur->w[1] = itmp[3];
    cur->w[2] = 0;
    cur->w[3] = 0;
    cur++;
    pkt->cur = cur;
}

void func_0018FFD8(R2Pkt *pkt, float *col, float cx, float cy, float r)
{
    R2Qw *cur = pkt->cur;
    float ftmp[4];
    s32 itmp[4];
    s32 *ip;
    float *fp;
    u64 prim;
    int i;
    u32 ang2;

    cur->d.lo = 0x1000000000000001UL;
    cur->d.hi = 1;
    cur++;
    cur->w[0] = (s32)col[0];
    cur->w[1] = (s32)col[1];
    cur->w[2] = (s32)col[2];
    cur->w[3] = (s32)col[3];
    cur++;
    {
        u64 tag = 0x1000400000000011UL;
        u64 p42 = 0x42;
        prim = ((s32)col[3] != 0x80) ? p42 : 0xC2;
        cur->d.hi = 5;
        cur->d.lo = (prim << 47) | tag;
    }
    cur++;
    i = 0;
    ip = itmp;
    fp = ftmp;
    for (ang2 = 0x4000; i < 0x11; i++, ang2 += 0x1000) {
        ftmp[0] = cx + eff_sin_t[(i << 8) & 0xF00] * r;
        ftmp[1] = cy + eff_sin_t[(ang2 >> 4) & 0xFFF] * r * (7.0f / 6.0f);
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "vftoi4.xyzw $vf31, $vf31\n"
                         "sqc2     $vf31, 0(%1)"
                         :
                         : "r"(fp), "r"(ip)
                         : "memory");
        cur->w[0] = itmp[0];
        cur->w[1] = itmp[1];
        cur->w[2] = 0;
        cur->w[3] = 0;
        cur++;
    }
    pkt->cur = cur;
}

void func_00190120(R2Pkt *pkt, float *col, float x0, float y0, float x1, float y1)
{
    R2Qw *cur = pkt->cur;
    float ftmp[4];
    s32 itmp[4];
    s32 *ip;
    u64 prim;

    cur->d.lo = 0x1000000000000001UL;
    cur->d.hi = 1;
    cur++;
    cur->w[0] = (s32)col[0];
    cur->w[1] = (s32)col[1];
    cur->w[2] = (s32)col[2];
    cur->w[3] = (s32)col[3];
    cur++;
    prim = 0xC1;
    if ((s32)col[3] != 0x80) {
        prim = 0x41;
    }
    cur->d.hi = 5;
    cur->d.lo = (prim << 47) | 0x1000400000000002UL;
    ip = itmp;
    cur++;
    ftmp[0] = x0;
    ftmp[1] = y0;
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "vftoi4.xyzw $vf31, $vf31\n"
                     "sqc2     $vf31, 0(%1)"
                     :
                     : "r"(ftmp), "r"(ip)
                     : "memory");
    cur->w[0] = itmp[0];
    cur->w[1] = itmp[1];
    cur->w[2] = 0;
    cur->w[3] = 0;
    cur++;
    ftmp[0] = x1;
    ftmp[1] = y1;
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "vftoi4.xyzw $vf31, $vf31\n"
                     "sqc2     $vf31, 0(%1)"
                     :
                     : "r"(ftmp), "r"(ip)
                     : "memory");
    cur->w[0] = itmp[0];
    cur->w[1] = itmp[1];
    cur->w[2] = 0;
    cur->w[3] = 0;
    cur++;
    pkt->cur = cur;
}

extern void func_002DCFD8(float *, float *, float);
extern int func_002DD9B0(float *);

void func_00190230(R2Pkt *pkt, float *verts, int n, float *col, float *mat)
{
    float m[16];
    float v[4];
    s32 itmp[4];
    R2Qw *cur = pkt->cur;
    int flag = 0;
    int i;
    u64 prim;

    func_002DCE38(m, D_003142A0, mat);
    func_002DCE38(m, D_00314260, m);
    cur->d.lo = 0x1000000000000001UL;
    cur->d.hi = 1;
    cur++;
    cur->w[0] = (s32)col[0];
    cur->w[1] = (s32)col[1];
    cur->w[2] = (s32)col[2];
    cur->w[3] = (s32)col[3];
    cur++;
    {
        u64 p42 = 0x42;
        prim = ((s32)col[3] != 0x80) ? p42 : 0xC2;
        cur->d.hi = 5;
        cur->d.lo = (u64)n | 0x0000400000000000UL | (prim << 47) | 0x1000000000000000UL;
    }
    cur++;
    for (i = 0; i < n; i++) {
        VU0_COPY_VEC_VF31(v, (float *)((i << 4) + (u32)verts));
        v[3] = 1.0f;
        func_002DCE08(v, m, v);
        flag <<= 1;
        func_002DCFD8(v, v, v[3]);
        flag |= func_002DD9B0(v);
        flag &= 3;
        if (flag == 0) {
            s32 *ip = itmp;
            __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                             "vftoi4.xyzw $vf31, $vf31\n"
                             "sqc2     $vf31, 0(%1)"
                             :
                             : "r"(v), "r"(ip)
                             : "memory");
            cur->w[0] = itmp[0];
            cur->w[1] = itmp[1];
            cur->w[2] = 0;
            cur->w[3] = 0;
        } else {
            cur->w[3] = 0x8000;
        }
        cur++;
    }
    pkt->cur = cur;
}

void func_00190408(int prim, float *verts, int n, int col_arg)
{
    float *col = (float *)col_arg;
    R2Pkt pkt;
    s32 itmp[4];
    R2Qw *cur;
    int i;

    if ((s32)col[3] == 0x80) {
        prim |= 0x80;
    }
    func_0018FCE0(&pkt);
    func_0018FD88(&pkt, D_00303550);
    cur = pkt.cur;
    cur->d.hi = 0x51;
    cur->d.lo = (u64)n | 0x0000400000000000UL | ((u64)prim << 47) | 0x2000000000000000UL;
    cur++;
    for (i = 0; i < n; i++) {
        float *vp = (float *)((i << 4) + (u32)verts);
        itmp[0] = (s32)(col[0] * vp[2]) >> 8;
        itmp[1] = (s32)(col[1] * vp[2]) >> 8;
        itmp[2] = (s32)(col[2] * vp[2]) >> 8;
        itmp[3] = (s32)col[3];
        cur->w[0] = itmp[0];
        cur->w[1] = itmp[1];
        cur->w[2] = itmp[2];
        cur->w[3] = itmp[3];
        cur++;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "vftoi4.xyzw $vf31, $vf31\n"
                         "sqc2     $vf31, 0(%1)"
                         :
                         : "r"(vp), "r"(itmp)
                         : "memory");
        cur->w[0] = itmp[0];
        cur->w[1] = itmp[1];
        cur->w[2] = 0;
        cur->w[3] = 0;
        cur++;
    }
    pkt.cur = cur;
    func_0018FDD0(&pkt);
    func_0018FE28(&pkt);
}

void func_00190588(float cx, float cy, float w, float h, int a)
{
    float v[16];
    float hw = w * 0.5f;
    float hh = h * 0.5f;

    v[0] = cx - hw;
    v[1] = cy - hh;
    v[2] = 256.0f;
    v[4] = cx + hw;
    v[5] = cy - hh;
    v[6] = 256.0f;
    v[8] = cx - hw;
    v[9] = cy + hh;
    v[10] = 256.0f;
    v[12] = cx + hw;
    v[13] = cy + hh;
    v[14] = 256.0f;
    func_00190408(0x44, v, 4, a);
}

void func_00190608(int a, float cx, float cy, float w, float h)
{
    float v[16];
    float t[4];
    float *tp = t;
    float hw = w * 0.5f;
    float hh = h * 0.5f;

    v[0] = cx - hw;
    v[1] = cy - hh;
    v[2] = 256.0f;
    v[4] = cx + hw;
    v[5] = cy - hh;
    v[6] = 256.0f;
    v[8] = cx - hw;
    v[9] = cy + hh;
    v[10] = 256.0f;
    v[12] = cx + hw;
    v[13] = cy + hh;
    v[14] = 256.0f;
    VU0_COPY_VEC_VF31(tp, v);
    func_00190408(0x42, v, 5, a);
}

typedef struct RcAng3 {
    int a[3];
} RcAng3;
extern RcAng3 D_0056D600;

void func_00190698(int a, float cx, float cy, float r, float rot)
{
    RcAng3 ang = D_0056D600;
    float v[3][4];
    int i;
    int base_ang = (int)(rot * 65536.0f / 6.2831855f);
    int *ap;
    float *p;

    for (i = 0, ap = ang.a, p = &v[0][0]; i < 3; i++, ap++, p += 4) {
        unsigned int cur = base_ang + *ap;
        p[0] = cx + eff_sin_t[(cur >> 4) & 0xFFF] * r;
        p[1] = cy + eff_sin_t[((cur + 0x4000) >> 4) & 0xFFF] * r * (7.0f / 6.0f);
        if (i == 0) {
            p[2] = 256.0f;
        } else {
            p[2] = 176.0f;
        }
    }
    func_00190408(0x4C, &v[0][0], 3, a);
}

void func_001907A8(int a, float cx, float cy, float r, float rot)
{
    RcAng3 ang = D_0056D600;
    float v[4][4];
    int i;
    int base_ang = (int)(rot * 65536.0f / 6.2831855f);
    int *ap;
    float *p;
    float *tp = &v[3][0];

    for (i = 0, ap = ang.a, p = &v[0][0]; i < 3; i++, ap++, p += 4) {
        unsigned int cur = base_ang + *ap;
        p[0] = cx + eff_sin_t[(cur >> 4) & 0xFFF] * r;
        p[1] = cy + eff_sin_t[((cur + 0x4000) >> 4) & 0xFFF] * r * (7.0f / 6.0f);
        p[2] = 256.0f;
    }
    VU0_COPY_VEC_VF31(tp, &v[0][0]);
    func_00190408(0x42, &v[0][0], 4, a);
}

typedef struct {
    int a[4];
} RcAng4;

extern RcAng4 D_0056D610;
extern RcAng4 D_0056D620;

void func_001908B0(float cx, float cy, float r, float rot, int color)
{
    RcAng4 ang = D_0056D610;
    float v[4][4];
    int i;
    int base_ang = (int)(rot * 65536.0f / 6.2831855f);
    int *ap;
    float *p;

    for (i = 0, p = &v[0][0], ap = ang.a; i < 4; i++, ap++, p += 4) {
        unsigned int cur = base_ang + *ap;
        p[0] = eff_sin_t[(cur >> 4) & 0xFFF] * r;
        p[1] = eff_sin_t[((cur + 0x4000) >> 4) & 0xFFF] * r * (7.0f / 6.0f);
        if (i == 1 || i == 2) {
            p[0] *= 0.5f;
            p[1] *= 0.5f;
            p[2] = 240.0f;
        } else {
            p[2] = 256.0f;
        }
        p[0] += cx;
        p[1] += cy;
    }
    func_00190408(0x4C, &v[0][0], 4, color);
}

void func_00190A00(float cx, float cy, float r, float rot, int color)
{
    RcAng4 ang = D_0056D620;
    float v[5][4];
    int i;
    int base_ang = (int)(rot * 65536.0f / 6.2831855f);
    int *ap;
    float *p;
    float *closing_vertex;

    for (i = 0, closing_vertex = &v[4][0], ap = ang.a, p = &v[0][0]; i < 4; i++, ap++, p += 4) {
        unsigned int cur = base_ang + *ap;
        p[0] = eff_sin_t[(cur >> 4) & 0xFFF] * r;
        p[1] = eff_sin_t[((cur + 0x4000) >> 4) & 0xFFF] * r * (7.0f / 6.0f);
        p[2] = 256.0f;
        if (i & 1) {
            p[0] *= 0.5f;
            p[1] *= 0.5f;
        }
        p[0] += cx;
        p[1] += cy;
    }
    VU0_COPY_VEC_VF31(closing_vertex, &v[0][0]);
    func_00190408(0x42, &v[0][0], 5, color);
}

void func_00190B40(int a, float cx, float cy, float r) {
    float v[18][4];
    unsigned int ang = 0;
    float *p = &v[1][0];
    int i;

    v[0][0] = cx;
    v[0][1] = cy;
    for (i = 0; i < 17; i++) {
        p[0] = cx + eff_sin_t[(ang >> 4) & 0xFFF] * r;
        p[1] = cy + eff_sin_t[((ang + 0x4000) >> 4) & 0xFFF] * r * (7.0f / 6.0f);
        p[2] = 256.0f;
        ang += 0x1000;
        p += 4;
    }
    func_00190408(0x45, &v[0][0], 0x12, a);
}

void func_00190BF0(int a3, float cx, float cy, float r) {
    float v[17][4];
    unsigned int ang = 0;
    float *p = &v[0][0];
    int i;

    for (i = 0; i < 17; i++) {
        p[0] = cx + eff_sin_t[(ang >> 4) & 0xFFF] * r;
        p[1] = cy + eff_sin_t[((ang + 0x4000) >> 4) & 0xFFF] * r * (7.0f / 6.0f);
        p[2] = 256.0f;
        ang += 0x1000;
        p += 4;
    }
    func_00190408(0x42, &v[0][0], 0x11, a3);
}

void func_00190C98(int a, float cx, float cy, float r)
{
    float v[16];
    float hw = r * 0.5f;
    float x_in = hw * (2.0f / 3.0f);
    float y_out = hw * (7.0f / 6.0f);
    float y_in = x_in * (7.0f / 6.0f);

    v[0] = cx - hw;
    v[1] = cy - y_in;
    v[2] = 256.0f;
    v[4] = cx - x_in;
    v[5] = cy - y_out;
    v[6] = 256.0f;
    v[8] = cx + x_in;
    v[9] = cy + y_out;
    v[10] = 256.0f;
    v[12] = cx + hw;
    v[13] = cy + y_in;
    v[14] = 256.0f;
    func_00190408(0x44, v, 4, a);
    v[0] = cx + x_in;
    v[1] = cy - y_out;
    v[2] = 256.0f;
    v[4] = cx + hw;
    v[5] = cy - y_in;
    v[6] = 256.0f;
    v[8] = cx - hw;
    v[9] = cy + y_in;
    v[10] = 256.0f;
    v[12] = cx - x_in;
    v[13] = cy + y_out;
    v[14] = 256.0f;
    func_00190408(0x44, v, 4, a);
}

void func_00190DE8(float x0, float y0, float x1, float y1, int a) {
    float v[8];

    v[0] = x0;
    v[1] = y0;
    v[2] = 256.0f;
    v[3] = 0;
    v[4] = x1;
    v[5] = y1;
    v[6] = 256.0f;
    v[7] = 0;
    func_00190408(0x41, v, 2, a);
}
