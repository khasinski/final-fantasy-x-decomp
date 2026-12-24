/* Shared debug GIF/DMA line & box drawing helpers (Sub-family A: 9541, 9685, 9710, 9713, 9734, 9525, 9418).
 * .text in 9541: 0x01B01958..0x01B01F98 (9 functions).
 */
#include "common.h"
#include "ffx/dma_channel.h"

#include "ovl_resident.h"
#include "clip_vert.h"
#include "debug_gif_packet.h"
#include "vu0_overlay.h"

extern u8 g_pppCameraMatrix[];
extern u8 g_pppScreenMatrix[];
extern u64 g_GsEnvInitPacket[];
extern int g_debug_line_pkt_index;
extern float g_debug_cursor_pos[3];
extern DbgPkt *g_debug_line_pkts[2];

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
    g_debug_line_pkts[0] = (DbgPkt *)op_spr_alloc(0x90);
    g_debug_line_pkts[1] = (DbgPkt *)op_spr_alloc(0x90);
}

void effect_debug_line_pkt_free(void)
{
    op_spr_free(0x90);
    op_spr_free(0x90);
}

#define SHARED_FN effect_debug_draw_line_3d_gs
#define SHARED_S1 g_debug_line_pkt_index
#define SHARED_S2 g_debug_line_pkts
#define SHARED_S3 effect_gif_dma_send_scratchpad
#include "shared/func_01B01A18_09541.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

#define SHARED_FN effect_debug_draw_line_2d_gs
#define SHARED_S1 g_debug_line_pkt_index
#define SHARED_S2 g_debug_line_pkts
#define SHARED_S3 effect_gif_dma_send_scratchpad
#include "shared/func_01B01B28_09541.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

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
#define SHARED_S1 g_debug_cursor_pos
#define SHARED_S2 effect_debug_draw_line_3d
#include "shared/func_01B04028_09142.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
