#include "p6_short_visit.h"

typedef struct EgdBlur {
    EgoClass *klass;
    u32 unk04;
    struct EgdBlur *next;
    u32 unk0C;
    struct EgdBlur *head;
    u32 unk14;
    u16 unk18;
    u8 b1A;
    u8 b1B;
    u8 b1C;
    u8 pad1D[3];
    float f20;
} EgdBlur;

typedef struct Ovl09647Ctx {
    EgdBlur *cur;
    u8 b04;
    u8 b05;
} Ovl09647Ctx;

typedef struct {
    float x;
    float y;
} BlurVec2_09647_01b07360;

typedef struct BlurPktParams_09647_01b07360 {
    u32 col[4];          /* 0x00 */
    BlurVec2_09647_01b07360 pos;        /* 0x10 */
    float pad18[2];      /* 0x18 */
    unsigned long frame; /* 0x20 */
    unsigned long alpha; /* 0x28 */
    unsigned long xyoff; /* 0x30 */
    float zoom;          /* 0x38 */
    u32 pad3C;           /* 0x3C */
    u8 *pkt;             /* 0x40 */
    u8 pad44[28];        /* 0x44 */
    u8 ctx;              /* 0x60 */
    u8 pad61[15];        /* 0x61 */
} BlurPktParams_09647_01b07360;

extern u_long128 g_GsEnvTestEntry;
extern u8 *g_ego_packet_ptr;

void *Sg_GetDBuffDC(s32 *p);
void op_packet_add_ot_after_ppp(void *pkt, u32 qwc, s32 pri, s32 flag);

static inline void copy_xy(float *d, float *s) {
    d[0] = s[0];
    d[1] = s[1];
}

typedef union {
    unsigned long ul;
    u32 w[2];
    float f[2];
} GsDword;

typedef union {
    u_long128 q;
    u32 w[4];
} GsQword;

static inline void build_blur_pkt(BlurPktParams_09647_01b07360 *p) {
    GsDword *t2 = (GsDword *)p->pkt;
    GsDword *t1 = t2 + 12;
    unsigned long f;
    u16 ox = p->xyoff & 0xFFFF;
    u16 oy = (p->xyoff >> 32) & 0xFFFF;
    u32 x1 = ox + 8192;
    u32 y1;
    float tmp[2];
    float s0, t0, s1, t0_b;

    t2[0].ul = 0x5000000000000001UL;
    t2[1].ul = 0x000EEEEEUL;

    f = p->frame;
    {
        unsigned long a = ((f & 0x1FF) << 5) | (0xA000UL << 18);
        unsigned long b = (((f >> 15) & 0x1F) << 20) | ((f & 0x7E00) << 5);
        t2[2].ul = (a | b) | 0x28000000UL;
    }
    t2[3].ul = p->ctx + 6;
    t2[4].ul = 0x3001;
    t2[5].ul = p->ctx + 71;
    t2[6].ul = p->alpha;
    t2[7].ul = p->ctx + 66;
    t2[8].ul = 97;
    t2[9].ul = p->ctx + 20;
    t2[10].ul = 0x067C007FC00AUL;
    t2[11].ul = p->ctx + 8;

    copy_xy(tmp, &p->pos.x);

    t1[0].ul = (((((unsigned long)p->ctx << 9) | 92UL)) << 47) | 0xA000400000008001UL;
    t1[1].ul = 0x00E424242412UL;

    s0 = (tmp[0] - tmp[0] * p->zoom) * (1.0f / 1024.0f);
    t1[2].f[0] = s0;
    t0 = (tmp[1] - tmp[1] * p->zoom) * (1.0f / 1024.0f);
    t1[3].f[0] = 1.0f;
    t1[2].f[1] = t0;

    *(u_long128 *)&t1[4] = *(u_long128 *)p->col;
    t1[6].w[0] = ox;
    t1[6].w[1] = oy;
    t1[7].ul = 0;

    s1 = (tmp[0] + (512.0f - tmp[0]) * p->zoom) * (1.0f / 1024.0f);
    t1[8].f[0] = s1;
    t1[8].f[1] = t0;
    t1[12].f[0] = s0;
    t1[10].w[0] = x1;
    t1[10].w[1] = oy;
    t1[11].ul = 0;

    t0_b = (tmp[1] + (416.0f - tmp[1]) * p->zoom) * (1.0f / 1024.0f);
    t1[12].f[1] = t0_b;
    y1 = oy + 6656;
    t1[14].w[0] = ox;
    t1[14].w[1] = y1;
    t1[15].ul = 0;

    t1[16].f[0] = s1;
    t1[16].f[1] = t0_b;
    t1[18].w[0] = x1;
    t1[18].w[1] = y1;
    t1[19].ul = 0;

    ((GsQword *)&t1[20])->q = g_GsEnvTestEntry;

    p->pkt += 272;
}

void EgdBlur_visit(Ovl09647Ctx *arg0) {
    BlurPktParams_09647_01b07360 p;
    s32 dbIdx;
    EgdBlur *s1;
    u8 *dbuf;
    u8 *base;

    s1 = arg0->cur;
    if (s1->b1A == arg0->b05) {
        arg0->b04 = 0;
    } else {
        EgdBlur *s0 = s1->head;
        while (s0 != s1) {
            arg0->cur = s0;
            s0 = s0->next;
            arg0->cur->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)arg0);
        }
        arg0->cur = s1;
        s1->b1A = arg0->b05;
        arg0->b04 = 1;
    }

    if (arg0->cur->b1C != 0) {
        EgdBlur *cur;
        dbuf = (u8 *)Sg_GetDBuffDC(&dbIdx);
        base = g_ego_packet_ptr;
        p.frame = *(unsigned long *)(dbuf + (dbIdx & 1) * 40 + 16);
        p.pkt = base + 16;
        p.xyoff = *(unsigned long *)(dbuf + 128);
        p.ctx = 0;
        p.alpha = 68;
        p.pos.x = 255.5f;
        p.pos.y = 111.5f;
        p.col[0] = 128;
        p.col[1] = 128;
        p.col[2] = 128;
        cur = arg0->cur;
        p.col[3] = cur->b1C;
        p.zoom = cur->f20;
        build_blur_pkt(&p);
        op_packet_add_ot_after_ppp(base, (u32)(p.pkt - base) >> 4, 0, 0);
        g_ego_packet_ptr = p.pkt;
    }
}
