#include "common.h"
#include "ffx/dma_channel.h"

#include "ovl_resident.h"
extern void *D_01B06330[2];

void func_01B02510(void *p)
{
    while (func_002DA610(1, 0) & 0x10) {}
    sceDmaSync(DMA_GIF_CHANNEL, 0, 0);
    sceDmaSend(DMA_GIF_CHANNEL, DMA_SCRATCHPAD_CHAIN(p));
}

void func_01B02570(void)
{
    D_01B06330[0] = func_002B3888(0x90);
    D_01B06330[1] = func_002B3888(0x90);
}

void func_01B025B0(void)
{
    func_002B39C0(0x90);
    func_002B39C0(0x90);
}
