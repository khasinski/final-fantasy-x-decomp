#ifndef FFX_EE_REGS_H
#define FFX_EE_REGS_H

/* Registers that the game reads and writes by address. */
#define EE_T0_COUNT (*(volatile u32 *)0x10000000) /* volatile: EE T0_COUNT (HW MMIO) */
#define EE_T0_MODE (*(volatile u32 *)0x10000010) /* volatile: EE T0_MODE (HW MMIO) */
#define EE_T1_MODE (*(volatile u32 *)0x10000810) /* volatile: EE T1_MODE (HW MMIO) */
#define EE_TIMER_COUNT_HBLANK 0x83 /* clock source 3 (horizontal blank), bit 7 = count */
#define DMA_VIF1_CHCR (*(volatile s32 *)0x10009000) /* volatile: DMA D1_CHCR (VIF1) (HW MMIO) */
#define DMA_TO_SPR_CHCR (*(volatile s32 *)0x1000D400) /* volatile: DMA D9_CHCR (toSPR) (HW MMIO) */
#define DMA_TO_SPR_MADR (*(volatile s32 *)0x1000D410) /* volatile: DMA D9_MADR (toSPR) (HW MMIO) */
#define DMA_TO_SPR_QWC (*(volatile s32 *)0x1000D420) /* volatile: DMA D9_QWC (toSPR) (HW MMIO) */
#define DMA_TO_SPR_SADR (*(volatile s32 *)0x1000D480) /* volatile: DMA D9_SADR (toSPR) (HW MMIO) */

#define EE_SCRATCHPAD 0x70000000

#endif
