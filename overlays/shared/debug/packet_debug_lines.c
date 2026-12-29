/* Shared debug GIF/DMA line & box drawing helpers (Sub-family A: 9541, 9685, 9710, 9713, 9734, 9525, 9418).
 * .text in 9541: 0x01B01958..0x01B01F98 (9 functions).
 */
#include "common.h"
#include "ffx/dma_channel.h"

#include "shared/battle/resident_api.h"
#include "shared/draw/clip_vert.h"
#include "debug_line_packet.h"
#include "shared/draw/vu0_overlay.h"

extern u8 g_pppCameraMatrix[];
extern u8 g_pppScreenMatrix[];
extern float g_debug_cursor_pos[3];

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
    g_debug_line_pkts[0] = (DebugLinePacket *)op_spr_alloc(sizeof(DebugLinePacket));
    g_debug_line_pkts[1] = (DebugLinePacket *)op_spr_alloc(sizeof(DebugLinePacket));
}

void effect_debug_line_pkt_free(void)
{
    op_spr_free(sizeof(DebugLinePacket));
    op_spr_free(sizeof(DebugLinePacket));
}

#define DEBUG_LINE_FN effect_debug_draw_line_3d_gs
#include "debug_emit_line_xyz.inc.c"
#undef DEBUG_LINE_FN

#define DEBUG_LINE_FN effect_debug_draw_line_2d_gs
#include "debug_emit_line_xy.inc.c"
#undef DEBUG_LINE_FN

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

#define DEBUG_LINE_EMIT effect_debug_draw_line_3d_gs
#include "effect_debug_line_3d_draw.inc.c"

#define SHARED_FN effect_debug_draw_axis_cross
#define SHARED_S1 g_debug_cursor_pos
#define SHARED_S2 effect_debug_draw_line_3d
#include "debug_axis_cross_draw.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
