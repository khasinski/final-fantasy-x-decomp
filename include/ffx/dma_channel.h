#ifndef FFX_DMA_CHANNEL_H
#define FFX_DMA_CHANNEL_H

#include "common.h"

/* EE DMA channel control: STR is bit 8. */
typedef union DmaControl {
    u32 word;
    u8 bytes[4];
    struct {
        unsigned int direction : 1;
        unsigned int reserved1 : 1;
        unsigned int mode : 2;
        unsigned int reserved2 : 2;
        unsigned int tagTransfer : 1;
        unsigned int tagInterrupt : 1;
        unsigned int start : 1;
        unsigned int high : 23;
    } bits;
} DmaControl;

/* EE DMAC registers are spaced 16 bytes apart. */
typedef struct DmaChannelRegs {
    DmaControl chcr;
    u32 pad04[3];
    u32 madr;
    u32 pad14[3];
    u32 qwc;
    u32 pad24[3];
    u32 tadr;
    u32 pad34[3];
    u32 asr0;
    u32 pad44[3];
    u32 asr1;
    u32 pad54[11];
    u32 sadr;
} DmaChannelRegs;

typedef volatile DmaChannelRegs DmaChannel; /* volatile: DMA channel registers (HW MMIO) */

/* CHCR. STR also reads back as one while a transfer is in progress. */
#define DMA_CHCR_DIR 0x01  /* transfer from memory */
#define DMA_CHCR_TTE 0x40  /* tag transfer enable */
#define DMA_CHCR_TIE 0x80  /* tag interrupt enable */
#define DMA_CHCR_STR 0x100
#define DMA_CHCR_SEND_CHAIN (DMA_CHCR_STR | 0x5)

enum {
    DMA_CHAN_VIF0 = 0, DMA_CHAN_VIF1 = 1, DMA_CHAN_GIF = 2,
    DMA_CHAN_FROM_SPR = 8, DMA_CHAN_TO_SPR = 9
};

/* Wire format, including on hosts with 64-bit pointers. */
typedef struct OpDmaTag {
    u32 tag;
    u32 address;
    u32 upper[2];
} OpDmaTag;

/* The three graphics channels are addressed relative to VIF0 at 0x10008000. */
typedef struct DmaRegisterMap {
    DmaChannel vif0;
    u8 padVif0[0x1000 - sizeof(DmaChannel)];
    DmaChannel vif1;
    u8 padVif1[0x1000 - sizeof(DmaChannel)];
    DmaChannel gif;
} DmaRegisterMap;

/* Tags of a DMA chain, for packets of qwc quadwords. CNT: the next tag follows the data; NEXT: it is at the address of
 * the tag; REF: the data is at the address and the next tag follows this one; END: the last packet. */
#define DMA_TAG_CNT(qwc) (0x10000000ULL | (qwc))
#define DMA_TAG_NEXT(qwc) (0x20000000ULL | (qwc))
#define DMA_TAG_REF(qwc) (0x30000000ULL | (qwc))
#define DMA_TAG_END(qwc) (0x70000000ULL | (qwc))

/* Tag word of a record in a DMA packet: clears the quadword at offset, then stores the word. member is the field of the
 * record that lies there. The word goes through a variable of the caller. Needs vu0.h. */
#define DMA_PACKET_TAG(packet, offset, member, word, value) \
    do { \
        MMI_SQ_ZERO(offset, packet); \
        (word) = (value); \
        (packet)->member.tag = (word); \
    } while (0)

/* MADR and TADR select scratchpad memory with bit 31. */
#define DMA_SPR_BIT 0x80000000U
#define DMA_SCRATCHPAD_ADDR(packet) ((u32)(uptr)(packet) | DMA_SPR_BIT)
#define DMA_SCRATCHPAD_CHAIN(packet) ((const void *)((uptr)(packet) | DMA_SPR_BIT))

/* The top four bits of an EE address choose the cached, uncached or scratchpad view of the memory. DMA addresses
 * leave them out. DMA_SCRATCHPAD_CPU turns a scratchpad DMA address back into the pointer it was made from.
 * Host pointers have no view bits. */
#if defined(_R5900) || defined(__R5900__)
#define EE_ADDRESS_MASK 0x0FFFFFFFU
#define DMA_SCRATCHPAD_CPU(address) ((uptr)(address) & 0x7FFFFFFF)
#else
#define EE_ADDRESS_MASK (~(uptr)0)
#define DMA_SCRATCHPAD_CPU(address) ((uptr)(address) - 0x80000000U)
#endif

/* DEBT(ORDER): the menu writes CHCR in the delay slot of the following call. */
#define DMA_ENABLE_TAG_TRANSFER(channel) (((DmaChannelRegs *)(channel))->chcr.word |= 0x40)

#ifdef FFX_TARGET_JP
/* JP keeps the volatile mode write before the next SDK call. */
#define DMA_SET_NORMAL_MODE(channel) ((channel)->chcr.bytes[0] &= 0xF3)
#else
/* DEBT(ORDER): the final mode byte store fills the next call's delay slot. */
#define DMA_SET_NORMAL_MODE(channel) (((DmaChannelRegs *)(channel))->chcr.bytes[0] &= 0xF3)
#endif

/* The ABM and particle renderers load individual register addresses. */
#define DMA_GIF_MADR (*(volatile u32 *)0x1000A010) /* volatile: DMA D2_MADR (GIF) (HW MMIO) */
#define DMA_GIF_QWC (*(volatile u32 *)0x1000A020) /* volatile: DMA D2_QWC (GIF) (HW MMIO) */
#define DMA_STATUS (*(volatile u32 *)0x1000E010) /* volatile: DMA D_STAT (HW MMIO) */
#define DMA_GIF_COMPLETE 4U
#define DMA_GIF_CHANNEL ((DmaChannel *)0x1000A000)
#define DMA_FROM_SPR_CHANNEL ((DmaChannel *)0x1000D000) /* scratchpad to memory; sadr is the scratchpad address */

/* Waits for the end of the last GIF DMA transfer (D2_CHCR, bit 8 = STR). */
static inline void dmaWaitGif(void)
{
wait:
    if (*(volatile u32 *)0x1000A000 & DMA_CHCR_STR) { /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
        goto wait; /* DEBT(GOTO): the original builds the address again in every round; gcc moves it out of a while or do loop */
    }
}

extern DmaChannel *g_OpDmaGif; /* GIF channel cached by the effect renderer */

DmaChannel *sceDmaGetChan(int id);
void sceDmaSend(DmaChannel *channel, const void *chain);
void sceDmaSendN(DmaChannel *channel, const void *data, int count);
void sceDmaRecvN(DmaChannel *channel, void *data, int count);
int sceDmaSync(DmaChannel *channel, int mode, int timeout);

#endif
