#include "common.h"
#include "ffx/dma_channel.h"

#include "ovl_resident.h"
extern void *D_01B0F4B0[2];

void func_01B03420(void *p)
{
    while (func_002DA610(1, 0) & 0x10) {}
    sceDmaSync(DMA_GIF_CHANNEL, 0, 0);
    sceDmaSend(DMA_GIF_CHANNEL, DMA_SCRATCHPAD_CHAIN(p));
}

void func_01B03480(void)
{
    D_01B0F4B0[0] = func_002B3888(0x90);
    D_01B0F4B0[1] = func_002B3888(0x90);
}

void func_01B034C0(void)
{
    func_002B39C0(0x90);
    func_002B39C0(0x90);
}
