#include "ffx/dma_channel.h"
/* Shared 09142 (0x01B03AC8..0x01B03B28) & 09395 (0x01B04DD0..0x01B04E30). */
int sceGsSyncPath(int, int);

void effect_gif_dma_send_scratchpad(void *p)
{
    while (sceGsSyncPath(1, 0) & 0x10) {}
    sceDmaSync(DMA_GIF_CHANNEL, 0, 0);
    sceDmaSend(DMA_GIF_CHANNEL, DMA_SCRATCHPAD_CHAIN(p));
}
