/* Twin DMA + sprite resource helpers for 09575 (0x01B02398..0x01B02458) and 09574 (0x01B023F8..0x01B024B8). */
#include "common.h"
#include "ffx/dma_channel.h"

#include "shared/battle/resident_api.h"
extern void *g_debug_line_pkts[2];

void effect_gif_dma_send_scratchpad(void *p)
{
    while (sceGsSyncPath(1, 0) & 0x10) {}
    sceDmaSync(DMA_GIF_CHANNEL, 0, 0);
    sceDmaSend(DMA_GIF_CHANNEL, DMA_SCRATCHPAD_CHAIN(p));
}

void effect_debug_line_pkt_alloc(void)
{
    g_debug_line_pkts[0] = op_spr_alloc(0x90);
    g_debug_line_pkts[1] = op_spr_alloc(0x90);
}

void effect_debug_line_pkt_free(void)
{
    op_spr_free(0x90);
    op_spr_free(0x90);
}
