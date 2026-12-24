/* Shared debug GIF/DMA line & box drawing helpers (Sub-family A: 9541, 9685, 9710, 9713, 9734, 9525, 9418).
 * .text in 9541: 0x01B01958..0x01B01F98 (9 functions).
 */
#include "common.h"
#include "ffx/dma_channel.h"

#include "ovl_resident.h"
#include "clip_vert.h"
#include "vu0_overlay.h"
typedef unsigned long u64;

typedef struct DbgPkt_09541_shared_1958 {
    u_long128 dma;
    u64 q10;
    u64 q18;
    u64 q20;
    u64 q28;
    u64 q30;
    u64 q38;
    u64 q40;
    u64 q48;
    u32 w50;
    u32 w54;
    u32 w58;
    u32 w5c;
    u32 w60;
    u32 w64;
    u32 w68;
    u32 w6c;
    u64 q70;
    u64 q78;
    u64 q80;
    u64 q88;
} DbgPkt_09541_shared_1958;

extern u8 g_pppCameraMatrix[];
extern u8 g_pppScreenMatrix[];
extern u64 g_GsEnvInitPacket[];
extern int g_debug_line_pkt_index;
extern float D_01B005D0[3];
extern DbgPkt_09541_shared_1958 *g_debug_line_pkts[2];

extern void *op_spr_alloc(int);
extern void op_spr_free(int);
extern void sceVu0DivVectorXYZ(void *dst, const void *src, float divisor);

void effect_gif_dma_send_scratchpad(void *p)
{
    while (sceGsSyncPath(1, 0) & 0x10) {}
    sceDmaSync(DMA_GIF_CHANNEL, 0, 0);
    sceDmaSend(DMA_GIF_CHANNEL, DMA_SCRATCHPAD_CHAIN(p));
}

void effect_debug_line_pkt_alloc(void)
{
    g_debug_line_pkts[0] = (DbgPkt_09541_shared_1958 *)op_spr_alloc(0x90);
    g_debug_line_pkts[1] = (DbgPkt_09541_shared_1958 *)op_spr_alloc(0x90);
}

void effect_debug_line_pkt_free(void)
{
    op_spr_free(0x90);
    op_spr_free(0x90);
}

void effect_debug_draw_line_3d_gs(u32 x0, u32 y0, u32 z0, u32 x1, u32 y1, u32 z1, u64 rgba)
{
    DbgPkt_09541_shared_1958 *pkt;

    g_debug_line_pkt_index ^= 1;
    pkt = g_debug_line_pkts[g_debug_line_pkt_index];
    pkt->dma = (u_long128)0x70000008ULL;
    pkt->q10 = 0x1000000000000002ULL;
    pkt->q18 = 0xEULL;
    pkt->q20 = rgba;
    pkt->q28 = 0x1ULL;
    pkt->q30 = 0x31000108ULL;
    pkt->q38 = 0x4EULL;
    pkt->q40 = 0x2000C00000000001ULL;
    pkt->q48 = 0x55ULL;
    pkt->w50 = x0;
    pkt->w54 = y0;
    pkt->w58 = z0;
    pkt->w5c = 0;
    pkt->w60 = x1;
    pkt->w64 = y1;
    pkt->w68 = z1;
    pkt->w6c = 0;
    pkt->q70 = 0x1000000000008001ULL;
    pkt->q78 = 0xEULL;
    pkt->q80 = g_GsEnvInitPacket[6];
    pkt->q88 = g_GsEnvInitPacket[7];
    effect_gif_dma_send_scratchpad(pkt);
}

void effect_debug_draw_line_2d_gs(u32 x0, u32 y0, u32 x1, u32 y1, u64 rgba)
{
    DbgPkt_09541_shared_1958 *pkt;

    g_debug_line_pkt_index ^= 1;
    pkt = g_debug_line_pkts[g_debug_line_pkt_index];
    pkt->dma = (u_long128)0x70000008ULL;
    pkt->q10 = 0x1000000000000002ULL;
    pkt->q18 = 0xEULL;
    pkt->q20 = rgba;
    pkt->q28 = 0x1ULL;
    pkt->q30 = 0x31000108ULL;
    pkt->q38 = 0x4EULL;
    pkt->q40 = 0x2000C00000000001ULL;
    pkt->q48 = 0x55ULL;
    pkt->w50 = x0;
    pkt->w54 = y0;
    pkt->w58 = 0xFFFF00;
    pkt->w5c = 0;
    pkt->w60 = x1;
    pkt->w64 = y1;
    pkt->w68 = 0xFFFF00;
    pkt->w6c = 0;
    pkt->q70 = 0x1000000000008001ULL;
    pkt->q78 = 0xEULL;
    pkt->q80 = g_GsEnvInitPacket[6];
    pkt->q88 = g_GsEnvInitPacket[7];
    effect_gif_dma_send_scratchpad(pkt);
}

void effect_debug_draw_line_2d(u32 x0, u32 y0, u32 x1, u32 y1, u64 rgba)
{
    effect_debug_line_pkt_alloc();
    effect_debug_draw_line_2d_gs((x0 << 4) + 0x8000, (y0 << 4) + 0x8000, (x1 << 4) + 0x8000, (y1 << 4) + 0x8000, rgba);
    effect_debug_line_pkt_free();
}

void vu0_ftoi4_xy(s32 *dst, float *src)
{
    OVL_FTOI4XY_NR(dst, src);
}

void effect_debug_draw_line_3d(void *mtx, float *p0, float *p1, u64 rgba)
{
    float cur[4];
    float step[4];
    float proj[4];
    ClipVert vcur;
    ClipVert vprev;
    int i;

    step[0] = (p1[0] - p0[0]) * 0.125f;
    step[1] = (p1[1] - p0[1]) * 0.125f;
    step[2] = (p1[2] - p0[2]) * 0.125f;
    cur[0] = p0[0];
    cur[1] = p0[1];
    cur[2] = p0[2];
    cur[3] = 1.0f;
    effect_debug_line_pkt_alloc();
    i = 9;
    do {
        float w;
        sceVu0ApplyMatrix(proj, mtx, cur);
        w = proj[3];
        if (w > 0.0f) {
            sceVu0DivVectorXYZ(proj, proj, w);
            if (sceVu0ClipScreen(proj) == 0) {
                vu0_ftoi4_xy(&vcur.x, proj);
                vcur.f10 = proj[3];
                vcur.clipped = 0;
            } else {
                vcur.clipped = 1;
            }
        } else {
            vcur.clipped = 1;
        }
        if (i != 9 && vcur.clipped == 0 && vprev.clipped == 0) {
            effect_debug_draw_line_3d_gs(vprev.x, vprev.y, vprev.z, vcur.x, vcur.y, vcur.z, rgba);
        }
        i--;
        vprev = vcur;
        cur[0] += step[0];
        cur[1] += step[1];
        cur[2] += step[2];
    } while (i != 0);
    effect_debug_line_pkt_free();
}

#define SHARED_FN effect_debug_draw_axis_cross
#define SHARED_S1 D_01B005D0
#define SHARED_S2 effect_debug_draw_line_3d
#include "shared/func_01B04028_09142.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
