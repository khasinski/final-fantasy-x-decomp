#include "ffx/gs_regs.h"
#include "environment_draw.h"

#include "shared/battle/resident_api.h"
#include "blit_packet.h"

extern u_long128 g_GsEnvInitPacket[];

void scan_ot_blend_scratch_to_fb(ScanBlitPacket *pkt, float alpha, float u0, float v0, float u1, float v1, float x0, float y0, float x1, float y1)
{
    s32 idx;
    u8 *db = (u8 *)Sg_GetDBuffDC(&idx);
    u8 *env;
    u_long128 *tbl = g_GsEnvInitPacket;

    pkt->setupTag[0] = 0x8000000000000001ULL;
    pkt->setupTag[1] = 0x000000EEEEEEEEEEULL;

    pkt->clamp[0] = 5;
    pkt->clamp[1] = GS_REG_CLAMP_1;

    pkt->test[0] = 0x00030003ULL;
    pkt->test[1] = GS_REG_TEST_1;

    pkt->texa[0] = 0x0000008000000080ULL;
    pkt->texa[1] = 59;

    pkt->alpha[0] = 68;
    pkt->alpha[1] = GS_REG_ALPHA_1;

    pkt->tex0[0] = 0x000264A21A00ULL;
    pkt->tex0[1] = GS_REG_TEX0_1;

    pkt->tex1[0] = 97;
    pkt->tex1[1] = GS_REG_TEX1_1;

    env = scan_draw_env(db, &idx);
    pkt->frame[0] = ((u64)(s32)(*(u64 *)env & 0x1FF) | 0x01080000ULL) | 0x0000000100000000ULL;
    pkt->frame[1] = GS_REG_FRAME_1;

    pkt->xyOffset[0] = *(u64 *)(env + 0x20);
    pkt->xyOffset[1] = GS_REG_XYOFFSET_1;

    pkt->spriteTag[0] = 0x502B400000000001ULL;
    pkt->spriteTag[1] = 0x00042412ULL;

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

    pkt->restore[1] = tbl[2];
    pkt->restoreTag[0] = 0x3000000000008001ULL;
    pkt->restoreTag[1] = 0x000000EEEEEEEEEEULL;
    pkt->restore[0] = tbl[6];
    pkt->restore[2] = tbl[7];

    op_packet_add_ot_after_ppp(pkt, 20, 1, 0);
}
