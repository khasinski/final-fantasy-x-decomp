/* tu_349 0x2dc110-0x2dc580: medium; unk_2DC110 (config/tu_map.tsv) */
/* Three small device functions: pause a DMA channel, which clears its start bit while DMA is suspended and returns
 * the old control word, restart a channel with a given control word, and test whether VU0 runs a microprogram.
 * platform_2DC2B0.c uses the VU0 test before it saves or restores the VU0 registers. */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/vu0_dev.h"

typedef struct Vu0RegisterState {
    u_long128 vf[32];
    u32 status;
    u32 mac;
    u32 clip;
    u32 r;
    u32 i;
    u32 q;
    u16 vi[16];
} Vu0RegisterState;

#ifdef FFX_TARGET_JP
/* The two early DMA entry points both clear STR and return its old value. */
static inline u32 dmaClearStart(volatile u32 *p) /* volatile: DMA CHCR register (HW MMIO) */
{
    DmaControl chcr;
    int was_running;
    chcr.word = *p;
    was_running = chcr.bits.start;
    chcr.bits.start = 0;
    *p = chcr.word;
    return was_running;
}
#endif

u32 sceDmaPause(volatile u32 *p) /* volatile: DMA CHCR register (HW MMIO) */
{
#ifdef FFX_TARGET_JP
    return dmaClearStart(p);
#else
    u32 old;

    if (*(volatile u32 *)0x1000F520 == 0) { /* volatile: DMA D_ENABLER (HW MMIO) */
        *(volatile u32 *)0x1000F590 = 0x1000; /* volatile: DMA D_ENABLEW (HW MMIO) */
    }
    old = *p;
    *p = old & ~0x100;
    *(volatile u32 *)0x1000F590 = 0; /* volatile: DMA D_ENABLEW (HW MMIO) */
    return old;
#endif
}

u32 sceDmaRestart(u32 *p, u32 v)
{
#ifdef FFX_TARGET_JP
    return dmaClearStart(p);
#else
    u32 old = *p;
    *p = v;
    return (old >> 8) & 1;
#endif
}

#ifdef FFX_TARGET_JP
extern char g_SceDmaCallbackMsg[];

int sceDmaCallback(void)
{
    printf(g_SceDmaCallbackMsg);
    return 0;
}
#endif

int sceDevVu0CheckBusy(void *buf)
{
    u32 v;

    VU0_GET_VPU_STAT(v);
    return (v & 0xF) == 1;
}
