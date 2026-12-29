/* tu_146 0x18fce0-0x190e38: medium; rcPacket (config/tu_map.tsv) */
/* Small GS packets of the rc module. The packet helpers open, close and send a DMA packet; rcefMain.c uses them
 * for its color overlay. The rcPacket shapes write a rectangle, circle, line or 3D point strip into an open packet
 * for the debug display in rcbgDebug.c. The rcPrim shapes (box, triangle, cross, line and more) are sent at once and
 * draw the marks of the minimap in rcbgGuide.c. */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"
#include "vu0.h"

void rcPacketDataInit(R2Pkt *b) {
    b->cur = 0;
    b->base = 0;
}

void rcPacketDataSetAdr(sptr *p, sptr v) {
    p[1] = v;
    p[0] = v;
}

void rcPacketDataFree(void **p) {
    if (*p != 0) {
        _rcFree(*p);
        *p = 0;
    }
}

void rcPacketDataAlloc(void **p, int size) {
    *p = _rcAlloc(size, g_RcPacketSrcFileName, 0x39);
}

void rcPacketDataOpen(R2Pkt *a, R2Pkt *b) {
    R2Qw *q = b->cur;

    a->base = q;
    a->cur = q + 1;
}

void rcPacketDataOpenAdr(R2Pkt *b, void *p) {
    b->base = p;
    b->cur = (R2Qw *)p + 1;
}

void rcPacketDataClose(R2Pkt *a, R2Pkt *b) {
    rcPacketDataCloseAdr(a);
    b->cur = a->cur;
}

int rcPacketDataCloseAdr(R2Pkt *b)
{
    u32 qwc;

    b->cur->d.lo = 0x1000000000008000UL;
    b->cur->d.hi = 0;
    b->cur++;
    qwc = (((uptr)b->cur - (uptr)b->base) >> 4) - 1;
    b->base->q = 0;
    b->base->w[0] = qwc | 0x70000000;
    return qwc;
}

void rcPacketDataDraw(R2Pkt *b) {
    DmaChannel *p = sceDmaGetChan(2);

    FlushCache(0);
    sceDmaSend(p, b->base);
    sceDmaSync(p, 0, 0);
}

void rcPacketRect(R2Pkt *pkt, float *col, float cx, float cy, float w, float h)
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
    VU0_FTOI4_VF31(ip, ftmp);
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

void rcPacketCircle(R2Pkt *pkt, float *col, float cx, float cy, float r)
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
        VU0_FTOI4_VF31(ip, fp);
        cur->w[0] = itmp[0];
        cur->w[1] = itmp[1];
        cur->w[2] = 0;
        cur->w[3] = 0;
        cur++;
    }
    pkt->cur = cur;
}

void rcPacketLine(R2Pkt *pkt, float *col, float x0, float y0, float x1, float y1)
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
    VU0_FTOI4_VF31(ip, ftmp);
    cur->w[0] = itmp[0];
    cur->w[1] = itmp[1];
    cur->w[2] = 0;
    cur->w[3] = 0;
    cur++;
    ftmp[0] = x1;
    ftmp[1] = y1;
    VU0_FTOI4_VF31(ip, ftmp);
    cur->w[0] = itmp[0];
    cur->w[1] = itmp[1];
    cur->w[2] = 0;
    cur->w[3] = 0;
    cur++;
    pkt->cur = cur;
}

extern void sceVu0DivVectorXYZ(float *, float *, float);
extern int sceVu0ClipScreen(float *);

void rcbgGuidePackPoints(R2Pkt *pkt, float *verts, int n, float *col, float *mat)
{
    float m[16];
    float v[4];
    s32 itmp[4];
    R2Qw *cur = pkt->cur;
    int flag = 0;
    int i;
    u64 prim;

    sceVu0MulMatrix(m, ms_camera_matrix, mat);
    sceVu0MulMatrix(m, g_ScreenMatrix, m);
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
        VU0_COPY_VEC_VF31(v, (float *)((i << 4) + (uptr)verts));
        v[3] = 1.0f;
        sceVu0ApplyMatrix(v, m, v);
        flag <<= 1;
        sceVu0DivVectorXYZ(v, v, v[3]);
        flag |= sceVu0ClipScreen(v);
        flag &= 3;
        if (flag == 0) {
            s32 *ip = itmp;
            VU0_FTOI4_VF31(ip, v);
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

void rcPrimDraw2D(int prim, float *verts, int n, float *col)
{
    R2Pkt pkt;
    s32 itmp[4];
    R2Qw *cur;
    int i;

    if ((s32)col[3] == 0x80) {
        prim |= 0x80;
    }
    rcPacketDataInit(&pkt);
    rcPacketDataOpenAdr(&pkt, g_SgPacketPtr);
    cur = pkt.cur;
    cur->d.hi = 0x51;
    cur->d.lo = (u64)n | 0x0000400000000000UL | ((u64)prim << 47) | 0x2000000000000000UL;
    cur++;
    for (i = 0; i < n; i++) {
        float *vp = (float *)((i << 4) + (uptr)verts);
        itmp[0] = (s32)(col[0] * vp[2]) >> 8;
        itmp[1] = (s32)(col[1] * vp[2]) >> 8;
        itmp[2] = (s32)(col[2] * vp[2]) >> 8;
        itmp[3] = (s32)col[3];
        cur->w[0] = itmp[0];
        cur->w[1] = itmp[1];
        cur->w[2] = itmp[2];
        cur->w[3] = itmp[3];
        cur++;
        VU0_FTOI4_VF31(itmp, vp);
        cur->w[0] = itmp[0];
        cur->w[1] = itmp[1];
        cur->w[2] = 0;
        cur->w[3] = 0;
        cur++;
    }
    pkt.cur = cur;
    rcPacketDataCloseAdr(&pkt);
    rcPacketDataDraw(&pkt);
}

void rcPrimBox(float cx, float cy, float w, float h, float *a)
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
    rcPrimDraw2D(0x44, v, 4, a);
}

void rcPrimBoxLine(float *a, float cx, float cy, float w, float h)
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
    rcPrimDraw2D(0x42, v, 5, a);
}

typedef struct RcAng3 {
    int a[3];
} RcAng3;
extern RcAng3 g_RcPrimTriAngles;

void rcPrimTri(float *a, float cx, float cy, float r, float rot)
{
    RcAng3 ang = g_RcPrimTriAngles;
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
    rcPrimDraw2D(0x4C, &v[0][0], 3, a);
}

void rcPrimTriLine(float *a, float cx, float cy, float r, float rot)
{
    RcAng3 ang = g_RcPrimTriAngles;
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
    rcPrimDraw2D(0x42, &v[0][0], 4, a);
}

typedef struct {
    int a[4];
} RcAng4;

extern RcAng4 g_RcPrimQuadFillAngles;
extern RcAng4 g_RcPrimQuadLineAngles;

void rcPrimDiamond(float cx, float cy, float r, float rot, float *color)
{
    RcAng4 ang = g_RcPrimQuadFillAngles;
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
    rcPrimDraw2D(0x4C, &v[0][0], 4, color);
}

void rcPrimDiamondLine(float cx, float cy, float r, float rot, float *color)
{
    RcAng4 ang = g_RcPrimQuadLineAngles;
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
    rcPrimDraw2D(0x42, &v[0][0], 5, color);
}

void rcPrimCircle(float *a, float cx, float cy, float r) {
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
    rcPrimDraw2D(0x45, &v[0][0], 0x12, a);
}

void rcPrimCircleLine(float *color, float cx, float cy, float r) {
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
    rcPrimDraw2D(0x42, &v[0][0], 0x11, color);
}

void rcPrimBatu(float *a, float cx, float cy, float r)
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
    rcPrimDraw2D(0x44, v, 4, a);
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
    rcPrimDraw2D(0x44, v, 4, a);
}

void rcPrimLine(float x0, float y0, float x1, float y1, float *a) {
    float v[8];

    v[0] = x0;
    v[1] = y0;
    v[2] = 256.0f;
    v[3] = 0;
    v[4] = x1;
    v[5] = y1;
    v[6] = 256.0f;
    v[7] = 0;
    rcPrimDraw2D(0x41, v, 2, a);
}
