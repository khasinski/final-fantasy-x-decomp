#include "ffx/dma_channel.h"
int func_002DA610(int, int);

void effect_gif_dma_send_scratchpad(void *p)
{
    while (func_002DA610(1, 0) & 0x10) {}
    sceDmaSync(DMA_GIF_CHANNEL, 0, 0);
    sceDmaSend(DMA_GIF_CHANNEL, DMA_SCRATCHPAD_CHAIN(p));
}
