/* tu_012 0x10de98-0x10ea50: low; ~Sg (config/tu_map.tsv) */
/* Two unrelated parts. The first sends GS drawing packets: code builds them in one half of the scratchpad, and
 * SendSpadToMFIFO copies them by DMA into a 2 MB ring buffer that VIF1 reads, then switches to the other half; the
 * map and character drawing uses it. The second, Ch_EffectPacketCreateMain, goes through the parts of a character
 * model and stores its materials, textures and triangles as a packet for effects. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"

/* The PAL build uses fixed addresses. The other link maps supply the same
 * symbols used by the MFIFO accessors. The store immediate is signed. */
#ifndef FFX_ADDR_g_SgMfifoSide
#define FFX_ADDR_g_SgMfifoSide 0x57EB30
#endif
#ifndef FFX_ADDR_g_SgMfifoFullWaits
#define FFX_ADDR_g_SgMfifoFullWaits 0x57EB3C
#endif
#define MFIFO_HI(addr) (((addr) + 0x8000) & 0xFFFF0000)
#define MFIFO_LO(addr) ((s16)(addr))

/* DEBT(FAKE): ee-gcc 2.9 schedules g_SgMfifoBase=a before g_SgMfifoBusyWaits=0 and lui v0,0x7000 before g_SgMfifoSide=0 when g_SgMfifoSide is non-volatile. */
s32 Sg_MFIFOInitState(s32 a) {
#if defined(_R5900) || defined(__R5900__)
    /* DEBT(REG): retain the g_SgMfifoSide base in a2 across the g_SgMfifoBase store; natural form 9 */
    register s32 hi2 __asm__("$6") = MFIFO_HI(FFX_ADDR_g_SgMfifoSide);
    /* DEBT(REG): g_SgMfifoFullWaits clear uses a separate base in a1; natural form 9 */
    register s32 hi5 __asm__("$5");
    g_SgMfifoBusyWaits = 0;
    /* DEBT(ORDER): keep g_SgMfifoBusyWaits=0 ahead of g_SgMfifoBase=a and hi2 live in a2; natural form 9 */
    __asm__("" : "+r"(a) : "r"(hi2) : "memory");
    g_SgMfifoBase = a;
    hi5 = MFIFO_HI(FFX_ADDR_g_SgMfifoFullWaits);
    /* DEBT(FAKE): prevent folding hi5 into hi2; natural form 9 */
    __asm__("" : : "r"(hi5));
    *(s32 *)(uptr)(hi2 + MFIFO_LO(FFX_ADDR_g_SgMfifoSide)) = 0;
    *(s32 *)(uptr)(hi5 + MFIFO_LO(FFX_ADDR_g_SgMfifoFullWaits)) = 0;
#else
    g_SgMfifoBusyWaits = 0;
    g_SgMfifoBase = a;
    g_SgMfifoSide = 0;
    g_SgMfifoFullWaits = 0;
#endif
    return 0x70000000;
}

void *Sg_GetSpadPtr(void)
{
    return (void *)(uptr)(g_SgMfifoSide ? 0x70002000 : 0x70000000);
}

void *Sg_GetSpadPtrOther(void)
{
    return (void *)(uptr)(g_SgMfifoSide ? 0x70000000 : 0x70002000);
}

void *Sg_GetSpadPtr_thunk(void)
{
    return Sg_GetSpadPtr();
}

#if defined(FFX_TARGET_OPM) && (defined(_R5900) || defined(__R5900__))
/* Keep DMA writes before the branch, including the final channel-start store.
 * The OPM timeout diagnostics below allow register reads in delay slots. */
__asm__(".set volatile");
#endif

void Sg_MFIFOReset(void)
{
    while (*(volatile u32 *)0x10009000 & 0x100) { /* volatile: DMA D1_CHCR (VIF1) (HW MMIO) */
    }
    while (*(volatile u32 *)0x1000D000 & 0x100) { /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
    }
    *(volatile s32 *)0x1000E000 = (*(volatile s32 *)0x1000E000 & ~0xC) | 0x8; /* volatile: DMA D_CTRL (HW MMIO) */
    *(volatile u32 *)0x1000E050 = 0x800000; /* volatile: DMA D_RBOR (HW MMIO) */
    *(volatile u32 *)0x1000E040 = 0x1FFFF0; /* volatile: DMA D_RBSR (HW MMIO) */
    *(volatile u32 *)0x1000D010 = 0x800000; /* volatile: DMA D8_MADR (fromSPR) (HW MMIO) */
    *(volatile u32 *)0x10009030 = 0x800000; /* volatile: DMA D1_TADR (VIF1) (HW MMIO) */
    *(volatile u32 *)0x10009010 = 0; /* volatile: DMA D1_MADR (VIF1) (HW MMIO) */
    *(volatile u32 *)0x10009020 = 0; /* volatile: DMA D1_QWC (VIF1) (HW MMIO) */
    *(volatile u32 *)0x10009000 = 0x1C5; /* volatile: DMA D1_CHCR (VIF1) (HW MMIO) */
    Sg_MFIFOInitState(0x800000);
}

s32 Sg_GetSpadQwc(s32 a)
{
    return (a - (g_SgMfifoSide ? 0x70002000 : 0x70000000)) >> 4;
}

void *SendSpadToMFIFO(void *addr)
{
    s32 qwc;
    u32 bytes;
    u32 free_bytes;

    if (g_SgMfifoSide != 0) {
        qwc = ((sptr)addr - 0x70002000) >> 4;
        if (qwc == 0) {
            return addr;
        }
        while (*(volatile u32 *)0x1000D000 & 0x100) { /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
            g_SgMfifoBusyWaits++;
        }
        bytes = qwc << 4;
        *(volatile u32 *)0x1000D080 = 0x2000; /* volatile: DMA D8_SADR (fromSPR) (HW MMIO) */
        *(volatile u32 *)0x1000D020 = qwc; /* volatile: DMA D8_QWC (fromSPR) (HW MMIO) */
        g_SgMfifoFullWaits--;
        do {
            u32 a = *(volatile u32 *)0x10009030; /* volatile: DMA D1_TADR (VIF1) (HW MMIO) */
            u32 b = *(volatile u32 *)0x1000D010; /* volatile: DMA D8_MADR (fromSPR) (HW MMIO) */
            if (a != b) {
                b -= 0x200000;
                free_bytes = (a - b) & 0x1FFFF0;
            } else {
                free_bytes = 0x200000;
            }
            (*(volatile s32 *)&g_SgMfifoFullWaits)++; /* volatile: VIF1/fromSPR ring-buffer wait spin counter */
        } while (bytes >= free_bytes);
        SYNC_DMA();
        *(volatile u32 *)0x1000D000 = 0x100; /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
        g_SgMfifoSide = 0;
        return (void *)0x70000000;
    } else {
        qwc = ((sptr)addr - 0x70000000) >> 4;
        if (qwc == 0) {
            return addr;
        }
        while (*(volatile u32 *)0x1000D000 & 0x100) { /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
            g_SgMfifoBusyWaits++;
        }
        bytes = qwc << 4;
        *(volatile u32 *)0x1000D080 = 0; /* volatile: DMA D8_SADR (fromSPR) (HW MMIO) */
        *(volatile u32 *)0x1000D020 = qwc; /* volatile: DMA D8_QWC (fromSPR) (HW MMIO) */
        g_SgMfifoFullWaits--;
        do {
            u32 a = *(volatile u32 *)0x10009030; /* volatile: DMA D1_TADR (VIF1) (HW MMIO) */
            u32 b = *(volatile u32 *)0x1000D010; /* volatile: DMA D8_MADR (fromSPR) (HW MMIO) */
            if (a != b) {
                b -= 0x200000;
                free_bytes = (a - b) & 0x1FFFF0;
            } else {
                free_bytes = 0x200000;
            }
            (*(volatile s32 *)&g_SgMfifoFullWaits)++; /* volatile: VIF1/fromSPR ring-buffer wait spin counter */
        } while (bytes >= free_bytes);
        SYNC_DMA();
        *(volatile u32 *)0x1000D000 = 0x100; /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
        g_SgMfifoSide = 1;
        return (void *)0x70002000;
    }
}

#if defined(FFX_TARGET_OPM) && (defined(_R5900) || defined(__R5900__))
__asm__(".set novolatile");
#endif

void *Sg_MFIFOGetSpadPtr(void)
{
    return Sg_GetSpadPtr();
}

void *Sg_MFIFOSendOrGetSpadPtr(void *addr)
{
    if (addr) {
        return SendSpadToMFIFO(addr);
    }
    return Sg_GetSpadPtr();
}

#ifdef FFX_TARGET_OPM
extern char g_SgMfifoLossFmt[], g_SgMfifoSeparator[], g_SgMfifoTimeoutFmt[];
extern char g_SgVifStatFmt[], g_SgVifFbrstFmt[], g_SgVifErrFmt[], g_SgVifMarkFmt[];
extern char g_SgVifCycleFmt[], g_SgVifModeFmt[], g_SgVifNumFmt[], g_SgVifMaskFmt[];
extern char g_SgVifCodeFmt[], g_SgVifItopsFmt[], g_SgVifBaseFmt[], g_SgVifOfstFmt[];
extern char g_SgVifTopsFmt[], g_SgVifItopFmt[], g_SgVifTopFmt[];

/* volatile: the timeout dump samples the VIF1 and DMA registers in pairs (HW MMIO). */
#define SG_DIAG_REG(offset) (*(volatile u32 *)(0x10000000 + (offset)))
#endif

void Sg_DbReport(void)
{
#ifdef FFX_TARGET_OPM
    if (g_SgMfifoBusyWaits >= 4 || *(volatile s32 *)&g_SgMfifoFullWaits != 0) {
        DebugPrintf(g_SgMfifoLossFmt, g_SgMfifoBusyWaits, *(volatile s32 *)&g_SgMfifoFullWaits);
    }
#else
    if (g_SgMfifoBusyWaits < 4) {
        *(volatile s32 *)&g_SgMfifoFullWaits; /* volatile: VIF1/fromSPR ring-buffer wait spin counter */
    }
#endif
}

void Sg_MFIFOEnd(void)
{
    u64 *p = Sg_GetSpadPtr();

    p[0] = 0xF0000000;
    p[1] = 0;
    SendSpadToMFIFO(p + 2);
    Sg_DbReport();
}

/* Wait until the DMA channel has cleared its transfer-in-progress bit. */
void Sg_MFIFOSpadSync(void)
{
    do { } while (DMA_FROM_SPR_CHCR & 0x100);
}

extern char g_SgVifResetFmt[];
void DebugPrintf(char *fmt, ...);
extern u16 g_ChrStripIndex;
extern EffectVtx *g_ChrStripCurVtx;
extern EffectVtx g_ChrStripRing[3];

void Sg_MFIFOSync(void)
{
    volatile int cnt = 0x1234; /* volatile: Square busy-wait timeout counter (Sg_MFIFOSync) */
    volatile int j; /* volatile: Square busy-wait delay loop counter (Sg_MFIFOSync) */

    while ((*(volatile s32 *)0x10009000 & 0x100) && cnt != 0) { /* volatile: DMA D1_CHCR (VIF1) (HW MMIO) */
        j = 0x4D2;
        do {
            j--;
        } while (j != -1);
        cnt--;
    }
    if (cnt == 0) {
#ifdef FFX_TARGET_OPM
        DebugPrintf(g_SgMfifoSeparator);
        DebugPrintf(g_SgMfifoTimeoutFmt, SG_DIAG_REG(0x9000));
        DebugPrintf(g_SgVifStatFmt, SG_DIAG_REG(0x3C00), SG_DIAG_REG(0x9000));
        DebugPrintf(g_SgVifFbrstFmt, SG_DIAG_REG(0x3C10), SG_DIAG_REG(0x9010));
        DebugPrintf(g_SgVifErrFmt, SG_DIAG_REG(0x3C20), SG_DIAG_REG(0x9020));
        DebugPrintf(g_SgVifMarkFmt, SG_DIAG_REG(0x3C30), SG_DIAG_REG(0x9030));
        DebugPrintf(g_SgVifCycleFmt, SG_DIAG_REG(0x3C40), SG_DIAG_REG(0x9040));
        DebugPrintf(g_SgVifModeFmt, SG_DIAG_REG(0x3C50), SG_DIAG_REG(0x9050));
        DebugPrintf(g_SgVifNumFmt, SG_DIAG_REG(0x3C60), SG_DIAG_REG(0xE000));
        DebugPrintf(g_SgVifMaskFmt, SG_DIAG_REG(0x3C70), SG_DIAG_REG(0xE010));
        DebugPrintf(g_SgVifCodeFmt, SG_DIAG_REG(0x3C80), SG_DIAG_REG(0xE020));
        DebugPrintf(g_SgVifItopsFmt, SG_DIAG_REG(0x3C90), SG_DIAG_REG(0xE030));
        DebugPrintf(g_SgVifBaseFmt, SG_DIAG_REG(0x3CA0), SG_DIAG_REG(0xE040));
        DebugPrintf(g_SgVifOfstFmt, SG_DIAG_REG(0x3CB0), SG_DIAG_REG(0xE050));
        DebugPrintf(g_SgVifTopsFmt, SG_DIAG_REG(0x3CC0), SG_DIAG_REG(0xE060));
        DebugPrintf(g_SgVifItopFmt, SG_DIAG_REG(0x3CD0), SG_DIAG_REG(0xF520));
        DebugPrintf(g_SgVifTopFmt, SG_DIAG_REG(0x3CE0), SG_DIAG_REG(0xF590));
        DebugPrintf(g_SgMfifoSeparator);
#endif
        *(volatile s32 *)0x10003C10 = 9; /* volatile: VIF1_FBRST (HW MMIO) */
        ((struct { s32 x; } *)0x10009000)->x &= ~0x100;
        DebugPrintf(g_SgVifResetFmt, g_SgFrameCount);
    }
    *(volatile s32 *)0x1000E000 &= ~0xC; /* volatile: DMA D_CTRL (HW MMIO) */
}

void Ch_EffectPacketStoreStrip(u16 *p)
{
    if (p == 0) {
        g_ChrStripIndex = 0;
        return;
    }
    g_ChrStripCurVtx = &g_ChrStripRing[g_ChrStripIndex % 3];
    g_ChrStripCurVtx->v = (p[0] & 0x8000) ? p[-((p[0] & 0x7FFF) * 4) / 3] : p[0];
    g_ChrStripCurVtx->n = (p[1] & 0x8000) ? p[-((p[1] & 0x7FFF) * 4) / 3 - 1] : p[1];
    g_ChrStripCurVtx->u = p[2];
    g_ChrStripCurVtx->t = p[3];
    if (g_ChrStripIndex >= 2) {
        if (g_ChrStripIndex & 1) {
            Ch_EffectPacketStorePoly(&g_ChrStripRing[(g_ChrStripIndex - 2) % 3], &g_ChrStripRing[(g_ChrStripIndex - 1) % 3], g_ChrStripCurVtx, 3);
        } else {
            Ch_EffectPacketStorePoly(&g_ChrStripRing[(g_ChrStripIndex - 1) % 3], &g_ChrStripRing[(g_ChrStripIndex - 2) % 3], g_ChrStripCurVtx, 3);
        }
    }
    g_ChrStripIndex++;
}

/* DEBT(CAST): the triangle list omits the unused count passed by the strip path. */
typedef int (*StoreTriangle)(EffectVtx *, EffectVtx *, EffectVtx *);

void Ch_EffectPacketCreateMain(ChrEnt *arg)
{
    u8 prev[3];
    EffectVtx tri[3];
    ChrSlotData *hdr;
    s32 cur_mode;
    s32 prev_mode;
    ChrModelPart *sub;
    s32 i;
    s32 j;
    u16 *p;

    hdr = arg->data;
    prev_mode = -1;
    cur_mode = 0;
    sub = DISC_PTR(ChrModelPart, hdr->parts);
    prev[1] = 0xFF;
    prev[2] = 0xFF;
    prev[0] = 0xFF;
    sg_setvtex_and_normal(arg->positions, arg->normals);
    for (i = 0; i < hdr->partCount; i++, sub++) {
        if (prev[1] != sub->material) {
            prev[1] = sub->material;
            prev_mode = -1;
            Ch_EffectPacketStoreMAT(sub->material);
        }
        if (prev[2] != sub->texture) {
            prev[2] = sub->texture;
            prev_mode = -1;
            Ch_EffectPacketStoreTEX(sub->texture);
        }
        if (prev[0] != sub->flags) {
            prev[0] = sub->flags;
            Ch_EffectPacketStoreTexAttr(sub->flags);
            cur_mode = (sub->flags >> 2) & 1;
        }
        if (prev_mode != cur_mode) {
            prev_mode = cur_mode;
            Ch_EffectPacketStorePRG(cur_mode);
        }
        j = 0;
        if (sub->flags & 1) {
            ChrStripBlock *s = DISC_PTR(ChrStripBlock, sub->data);

            for (; j < sub->count; j++) {
                u8 *cnts = s->lengths;
                s32 k;

                p = (u16 *)((u8 *)s + s->vertexOffset);
                for (k = 0; k < s->stripCount; k++) {
                    s32 m;

                    Ch_EffectPacketStoreStrip(0);
                    for (m = 0; m < cnts[k]; m++) {
                        Ch_EffectPacketStoreStrip(p);
                        p += 4;
                    }
                }
                s = (ChrStripBlock *)((u8 *)s + s->quadwords * 16);
            }
        } else {
            p = DISC_PTR(u16, sub->data);
            for (; j < (s32)((u32)sub->count / 3); j++) {
                tri[0].v = (p[0] & 0x8000) ? p[-((p[0] & 0x7FFF) * 4) / 3] : p[0];
                tri[0].n = (p[1] & 0x8000) ? p[-((p[1] & 0x7FFF) * 4) / 3 - 1] : p[1];
                tri[0].u = p[2];
                tri[0].t = p[3];
                p += 4;
                tri[1].v = (p[0] & 0x8000) ? p[-((p[0] & 0x7FFF) * 4) / 3] : p[0];
                tri[1].n = (p[1] & 0x8000) ? p[-((p[1] & 0x7FFF) * 4) / 3 - 1] : p[1];
                tri[1].u = p[2];
                tri[1].t = p[3];
                p += 4;
                tri[2].v = (p[0] & 0x8000) ? p[-((p[0] & 0x7FFF) * 4) / 3] : p[0];
                tri[2].n = (p[1] & 0x8000) ? p[-((p[1] & 0x7FFF) * 4) / 3 - 1] : p[1];
                tri[2].u = p[2];
                tri[2].t = p[3];
                p += 4;
                ((StoreTriangle)Ch_EffectPacketStorePoly)(&tri[0], &tri[1], &tri[2]);
            }
        }
    }
    Ch_EffectPacketStoreEND();
}
