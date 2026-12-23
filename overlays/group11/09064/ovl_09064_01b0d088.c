#include "common.h"

#include "ovl_resident.h"
typedef unsigned long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct PktD088 {
    u128 q00;                 /* 0x00 */
    u64 d10[2];               /* 0x10 */
    u64 d20[2];               /* 0x20 */
    u64 d30[2];               /* 0x30 */
    u64 d40[2];               /* 0x40 */
    u64 d50[2];               /* 0x50 */
    u64 d60[2];               /* 0x60 */
    u64 d70[2];               /* 0x70 */
    u64 d80[2];               /* 0x80 */
    u64 d90[2];               /* 0x90 */
    u64 dA0[2];               /* 0xA0 */
    float s0, t0, q0;         /* 0xB0 */
    u32 padBC;                /* 0xBC */
    u32 r, g, b, a;           /* 0xC0 */
    u32 x0, y0, z0, padDC;    /* 0xD0 */
    float s1, t1, q1;         /* 0xE0 */
    u32 padEC;                /* 0xEC */
    u32 x1, y1, z1, padFC;    /* 0xF0 */
    u64 d100[2];              /* 0x100 */
    u128 q110;                /* 0x110 */
    u128 q120;                /* 0x120 */
    u128 q130;                /* 0x130 */
} PktD088;

extern u128 g_GsEnvInitPacket[];

void scan_ot_blend_scratch_to_fb(PktD088 *pkt, float alpha, float u0, float v0, float u1, float v1, float x0, float y0, float x1, float y1)
{
    volatile s32 idx; /* DEBT(FAKE): volatile delays reload of idx until after packet setup */
    u8 *db = (u8 *)Sg_GetDBuffDC(&idx);
    u8 *env;
    u128 *tbl = g_GsEnvInitPacket;

    pkt->d10[0] = 0x8000000000000001ULL;
    pkt->d10[1] = 0x000000EEEEEEEEEEULL;

    pkt->d40[0] = 5;
    pkt->d40[1] = 8;

    pkt->d20[0] = 0x00030003ULL;
    pkt->d20[1] = 71;

    pkt->d30[0] = 0x0000008000000080ULL;
    pkt->d30[1] = 59;

    pkt->d80[0] = 68;
    pkt->d80[1] = 66;

    pkt->d50[0] = 0x000264A21A00ULL;
    pkt->d50[1] = 6;

    pkt->d70[0] = 97;
    pkt->d70[1] = 20;

    env = (idx & 1) ? (db + 0x1D0) : (db + 0x60);
    pkt->d60[0] = ((u64)(s32)(*(u64 *)env & 0x1FF) | 0x01080000ULL) | 0x0000000100000000ULL;
    pkt->d60[1] = 76;

    pkt->d90[0] = *(u64 *)(env + 0x20);
    pkt->d90[1] = 24;

    pkt->dA0[0] = 0x502B400000000001ULL;
    pkt->dA0[1] = 0x00042412ULL;

    pkt->s0 = u0 * 0.5f + 0.5f;
    pkt->t0 = (v0 * 0.5f + 0.5f) * 0.8125f;
    pkt->q0 = 1.0f;

    pkt->s1 = u1 * 0.5f + 0.5f;
    pkt->t1 = (v1 * 0.5f + 0.5f) * 0.8125f;
    pkt->q1 = 1.0f;

    pkt->x0 = (u32)(x0 * 256.0f * 16.0f - 8.0f + 32768.0f);
    pkt->y0 = (u32)(y0 * 208.0f * 16.0f - 8.0f + 32768.0f);
    pkt->z0 = 0x00FFFFFF;
    pkt->padBC = 0;

    pkt->x1 = (u32)(x1 * 256.0f * 16.0f - 9.0f + 32768.0f);
    pkt->y1 = (u32)(y1 * 208.0f * 16.0f - 9.0f + 32768.0f);
    pkt->z1 = 0x00FFFFFF;
    pkt->padEC = 0;

    pkt->r = 128;
    pkt->g = 128;
    pkt->b = 128;
    pkt->a = (u32)(alpha * 128.0f);

    pkt->q120 = tbl[2];
    pkt->d100[0] = 0x3000000000008001ULL;
    pkt->d100[1] = 0x000000EEEEEEEEEEULL;
    pkt->q110 = tbl[6];
    pkt->q130 = tbl[7];

    op_packet_add_ot_after_ppp(pkt, 20, 1, 0);
}
