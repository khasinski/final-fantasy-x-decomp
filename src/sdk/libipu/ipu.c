/* tu_355 0x2e2220-0x2e4250: medium; unk_2E2220 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/ee_intr.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/sif_rpc.h"

#ifdef FFX_TARGET_JP
#define IPU_SETTER static inline
#else
#define IPU_SETTER
#endif

IPU_SETTER void setD3_CHCR(u32 chcr)
{
    SDK_DISABLE_INTERRUPTS();
    DMAC_ENABLEW = DMAC_ENABLER | 0x10000;
    D8_CHCR = chcr;
    DMAC_ENABLEW = DMAC_ENABLER & 0xFFFEFFFF;
    SDK_ENABLE_INTERRUPTS();
}

IPU_SETTER void func_002E2288(u32 chcr)
{
    SDK_DISABLE_INTERRUPTS();
    DMAC_ENABLEW = DMAC_ENABLER | 0x10000;
    D9_CHCR = chcr;
    DMAC_ENABLEW = DMAC_ENABLER & 0xFFFEFFFF;
    SDK_ENABLE_INTERRUPTS();
}

typedef struct {
    u32 d9_madr;
    u32 d9_tadr;
    u32 d9_qwc;
    u32 d9_chcr;
    u32 d8_madr;
    u32 d8_qwc;
    u32 d8_chcr;
    u32 bp;
    u32 ctrl;
} IpuDmaEnv;

void sceIpuStopDMA(IpuDmaEnv *env)
{
    func_002E2288(1);
    env->d9_madr = *(volatile u32 *)0x1000B410; /* volatile: DMA D4_MADR (toIPU) (HW MMIO) */
    env->d9_tadr = *(volatile u32 *)0x1000B430; /* volatile: DMA D4_TADR (toIPU) (HW MMIO) */
    env->d9_qwc = *(volatile u32 *)0x1000B420; /* volatile: DMA D4_QWC (toIPU) (HW MMIO) */
    env->d9_chcr = *(volatile u32 *)0x1000B400; /* volatile: DMA D4_CHCR (toIPU) (HW MMIO) */
    while ((*(volatile u32 *)0x10002010 & 0xF0) != 0) { /* volatile: IPU_CTRL (HW MMIO) */
    }
    setD3_CHCR(0);
    env->d8_madr = *(volatile u32 *)0x1000B010; /* volatile: DMA D3_MADR (fromIPU) (HW MMIO) */
    env->d8_qwc = *(volatile u32 *)0x1000B020; /* volatile: DMA D3_QWC (fromIPU) (HW MMIO) */
    env->d8_chcr = *(volatile u32 *)0x1000B000; /* volatile: DMA D3_CHCR (fromIPU) (HW MMIO) */
    env->bp = *(volatile u32 *)0x10002020; /* volatile: IPU_BP (HW MMIO) */
    env->ctrl = *(volatile u32 *)0x10002010; /* volatile: IPU_CTRL (HW MMIO) */
}

void sceIpuRestartDMA(IpuDmaEnv *env)
{
    u32 bp = env->bp;
    u32 ifc = (bp >> 8) & 0xF;
    u32 fp = (bp >> 16) & 3;
    u32 fp_ifc = fp + ifc;
    u32 madr = env->d9_madr - (fp_ifc << 4);
    u32 qwc = env->d9_qwc + fp_ifc;
    u32 bit = bp & 0x7F;

    if (env->d8_madr != 0 && env->d8_qwc != 0) {
        *(volatile u32 *)0x1000B010 = env->d8_madr; /* volatile: DMA D3_MADR (fromIPU) (HW MMIO) */
        *(volatile u32 *)0x1000B020 = env->d8_qwc; /* volatile: DMA D3_QWC (fromIPU) (HW MMIO) */
        setD3_CHCR(env->d8_chcr | 0x100);
    }
    while (*(volatile s32 *)0x10002010 < 0) { /* volatile: IPU_CTRL (HW MMIO) */
    }
    *(volatile u32 *)0x10002000 = bit; /* volatile: IPU_CMD (HW MMIO) */
    while (*(volatile s32 *)0x10002010 < 0) { /* volatile: IPU_CTRL (HW MMIO) */
    }
    if (madr != 0 && qwc != 0) {
        *(volatile u32 *)0x1000B410 = madr; /* volatile: DMA D4_MADR (toIPU) (HW MMIO) */
        *(volatile u32 *)0x1000B430 = env->d9_tadr; /* volatile: DMA D4_TADR (toIPU) (HW MMIO) */
        *(volatile u32 *)0x1000B420 = qwc; /* volatile: DMA D4_QWC (toIPU) (HW MMIO) */
        func_002E2288(env->d9_chcr | 0x100);
    }
}

u32 sceIpuSync(int mode, int timeout)
{
    u32 ret = 0;

    switch (mode) {
    case 0:
        while (*(volatile s32 *)0x10002010 < 0) { /* volatile: IPU_CTRL (HW MMIO) */
        }
        ret = 0;
        break;
    case 1:
        ret = *(volatile u32 *)0x10002010 >> 31; /* volatile: IPU_CTRL (HW MMIO) */
        break;
    default:
        break;
    }
    return ret;
}

IPU_SETTER void func_002E2590(u32 chcr)
{
    SDK_DISABLE_INTERRUPTS();
    DMAC_ENABLEW = DMAC_ENABLER | 0x10000;
    D9_CHCR = chcr;
    DMAC_ENABLEW = DMAC_ENABLER & 0xFFFEFFFF;
    SDK_ENABLE_INTERRUPTS();
}

extern volatile u_long128 g_IpuIntraQuantMatrix[]; /* DEBT(FAKE): plain source table; volatile keeps the four FIFO loads in order */
extern u_long128 g_IpuVqClut[];

void sceIpuInit(void)
{
    func_002E2590(1);
    *(volatile u32 *)0x10002010 = 0x40000000; /* volatile: IPU_CTRL (HW MMIO) */
    while (*(volatile s32 *)0x10002010 < 0) { /* volatile: IPU_CTRL (HW MMIO) */
    }
    *(volatile u32 *)0x10002000 = 0; /* volatile: IPU_CMD (HW MMIO) */
    while (*(volatile s32 *)0x10002010 < 0) { /* volatile: IPU_CTRL (HW MMIO) */
    }
    *(volatile u_long128 *)0x10007010 = g_IpuIntraQuantMatrix[0]; /* volatile: IPU_in_FIFO (HW MMIO) */
    *(volatile u_long128 *)0x10007010 = g_IpuIntraQuantMatrix[1]; /* volatile: IPU_in_FIFO (HW MMIO) */
    *(volatile u_long128 *)0x10007010 = g_IpuIntraQuantMatrix[2]; /* volatile: IPU_in_FIFO (HW MMIO) */
    *(volatile u_long128 *)0x10007010 = g_IpuIntraQuantMatrix[3]; /* volatile: IPU_in_FIFO (HW MMIO) */
    *(volatile u_long128 *)0x10007010 = g_IpuIntraQuantMatrix[4]; /* volatile: IPU_in_FIFO (HW MMIO) */
    *(volatile u_long128 *)0x10007010 = g_IpuIntraQuantMatrix[4]; /* volatile: IPU_in_FIFO (HW MMIO) */
    *(volatile u_long128 *)0x10007010 = g_IpuIntraQuantMatrix[4]; /* volatile: IPU_in_FIFO (HW MMIO) */
    *(volatile u_long128 *)0x10007010 = g_IpuIntraQuantMatrix[4]; /* volatile: IPU_in_FIFO (HW MMIO) */
    *(volatile u32 *)0x10002000 = 0x50000000; /* volatile: IPU_CMD (HW MMIO) */
    while (*(volatile s32 *)0x10002010 < 0) { /* volatile: IPU_CTRL (HW MMIO) */
    }
    *(volatile u32 *)0x10002000 = 0x58000000; /* volatile: IPU_CMD (HW MMIO) */
    while (*(volatile s32 *)0x10002010 < 0) { /* volatile: IPU_CTRL (HW MMIO) */
    }
    *(volatile u_long128 *)0x10007010 = g_IpuVqClut[0]; /* volatile: IPU_in_FIFO (HW MMIO) */
    *(volatile u_long128 *)0x10007010 = g_IpuVqClut[1]; /* volatile: IPU_in_FIFO (HW MMIO) */
    *(volatile u32 *)0x10002000 = 0x60000000; /* volatile: IPU_CMD (HW MMIO) */
    while (*(volatile s32 *)0x10002010 < 0) { /* volatile: IPU_CTRL (HW MMIO) */
    }
    *(volatile u32 *)0x10002000 = 0x90000000; /* volatile: IPU_CMD (HW MMIO) */
    while (*(volatile s32 *)0x10002010 < 0) { /* volatile: IPU_CTRL (HW MMIO) */
    }
    *(volatile u32 *)0x10002010 = 0x40000000; /* volatile: IPU_CTRL (HW MMIO) */
    while (*(volatile s32 *)0x10002010 < 0) { /* volatile: IPU_CTRL (HW MMIO) */
    }
    *(volatile u32 *)0x10002000 = 0; /* volatile: IPU_CMD (HW MMIO) */
    while (*(volatile s32 *)0x10002010 < 0) { /* volatile: IPU_CTRL (HW MMIO) */
    }
}

#ifndef FFX_PARTIAL_EE
/* IPU input order, least significant byte first in each quadword. The
 * intra matrix occupies four transfers. The non-intra matrix repeats
 * the flat fifth row four times. */
volatile u_long128 g_IpuIntraQuantMatrix[5] PAL_DATA("ipu_quant") = {
    U128(1B1A181A16161616, 1616131013101008),
    U128(1D2222221D1D1D1B, 1B1B1A1A1A1A1B1B),
    U128(2223232526252222, 20201D1D1B1B1D1D),
    U128(5345453A38382E2E, 3030282828262623),
    U128(1010101010101010, 1010101010101010)
};
/* SETVQ receives eight 16-bit CLUT entries in each FIFO write. */
u_long128 g_IpuVqClut[2] PAL_DATA("ipu_vq") = {
    U128(1CE718C614A51084, 03E0084204210000),
    U128(39CE7FFF35AD318C, 7C00294A2529001F)
};
#endif
