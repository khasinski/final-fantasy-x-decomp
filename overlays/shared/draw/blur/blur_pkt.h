#ifndef OVL_BLUR_PKT_H
#define OVL_BLUR_PKT_H

#include "common.h"

typedef struct {
    float x;
    float y;
} BlurVec2;

typedef struct BlurPktParams {
    u32 col[4];          /* 0x00 */
    BlurVec2 pos;        /* 0x10 */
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
} BlurPktParams;

typedef union {
    unsigned long ul;
    u32 w[2];
    float f[2];
} GsDword;

static inline void copy_xy(float *d, float *s) {
    d[0] = s[0];
    d[1] = s[1];
}

static inline void build_blur_pkt(BlurPktParams *params) {
    GsDword *t2 = (GsDword *)params->pkt;
    GsDword *t1 = t2 + 12;
    unsigned long f;
    u16 ox = params->xyoff & 0xFFFF;
    u16 oy = (params->xyoff >> 32) & 0xFFFF;
    u32 x1 = ox + 8192;
    u32 y1;
    float tmp[2];
    float s0, t0, s1, t0_b;

    t2[0].ul = 0x5000000000000001UL;
    t2[1].ul = 0x000EEEEEUL;

    f = params->frame;
    {
        unsigned long a = ((f & 0x1FF) << 5) | (0xA000UL << 18);
        unsigned long b = (((f >> 15) & 0x1F) << 20) | ((f & 0x7E00) << 5);
        t2[2].ul = (a | b) | 0x28000000UL;
    }
    t2[3].ul = params->ctx + 6;
    t2[4].ul = 0x3001;
    t2[5].ul = params->ctx + 71;
    t2[6].ul = params->alpha;
    t2[7].ul = params->ctx + 66;
    t2[8].ul = 97;
    t2[9].ul = params->ctx + 20;
    t2[10].ul = 0x067C007FC00AUL;
    t2[11].ul = params->ctx + 8;

    copy_xy(tmp, &params->pos.x);

    t1[0].ul = (((((unsigned long)params->ctx << 9) | 92UL)) << 47) | 0x9000400000008001UL;
    t1[1].ul = 0x000424242412UL;

    s0 = (tmp[0] - tmp[0] * params->zoom) * (1.0f / 1024.0f);
    t1[2].f[0] = s0;
    t0 = (tmp[1] - tmp[1] * params->zoom) * (1.0f / 1024.0f);
    t1[3].f[0] = 1.0f;
    t1[2].f[1] = t0;

    *(u_long128 *)&t1[4] = *(u_long128 *)params->col;
    t1[6].w[0] = ox;
    t1[6].w[1] = oy;
    t1[7].ul = 0;

    s1 = (tmp[0] + (512.0f - tmp[0]) * params->zoom) * (1.0f / 1024.0f);
    t1[8].f[0] = s1;
    t1[8].f[1] = t0;
    t1[12].f[0] = s0;
    t1[10].w[0] = x1;
    t1[10].w[1] = oy;
    t1[11].ul = 0;

    t0_b = (tmp[1] + (416.0f - tmp[1]) * params->zoom) * (1.0f / 1024.0f);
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

    params->pkt += 256;
}

#endif /* OVL_BLUR_PKT_H */
