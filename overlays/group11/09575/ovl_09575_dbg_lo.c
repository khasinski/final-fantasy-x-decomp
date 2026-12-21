/* Twin DMA + sprite resource helpers for 09575 (0x01B02398..0x01B02458) and 09574 (0x01B023F8..0x01B024B8). */
#include "common.h"
#include "ffx/dma_channel.h"

#include "ovl_resident.h"
extern void *D_01B03E50[2];

void func_01B02398(void *p)
{
    while (func_002DA610(1, 0) & 0x10) {}
    sceDmaSync(DMA_GIF_CHANNEL, 0, 0);
    sceDmaSend(DMA_GIF_CHANNEL, DMA_SCRATCHPAD_CHAIN(p));
}

void func_01B023F8(void)
{
    D_01B03E50[0] = func_002B3888(0x90);
    D_01B03E50[1] = func_002B3888(0x90);
}

void func_01B02438(void)
{
    func_002B39C0(0x90);
    func_002B39C0(0x90);
}
