#include "ffx/dma_channel.h"
/* Overlay 09089: optional callbacks and DMA submission. */
void func_01B02430(void) {  }
int func_01B02438(void) { return 0; }
void func_01B02440(void) {  }
int func_01B02448(void) { return 0; }
void func_01B02450(void) {  }
int func_01B02458(void) { return 0; }
void func_01B02460(void) {  }
void func_01B02468(void) {  }
void func_01B02470(void) {  }

int sceGsSyncPath(int, int);
void effect_gif_dma_send_scratchpad(void *p)
{
    while (sceGsSyncPath(1, 0) & 0x10) {}
    sceDmaSync(DMA_GIF_CHANNEL, 0, 0);
    sceDmaSend(DMA_GIF_CHANNEL, DMA_SCRATCHPAD_CHAIN(p));
}
