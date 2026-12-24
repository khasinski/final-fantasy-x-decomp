#ifndef FFX_MENU_PACKET_H
#define FFX_MENU_PACKET_H

#include "common.h"

/* First quadword of a menu packet: DMA tag and two VIF codes, 0x10 bytes. */
typedef struct TkDmaTag {
    /* 0x00 */ u16 qwc;
    /* 0x02 */ u8 mark;
    /* 0x03 */ u8 control;
    /* 0x04 */ u32 address;
    /* 0x08 */ u32 vifNop;
    /* 0x0C */ u32 vifDirect;
} TkDmaTag;

/* The first quadword is the DMA CNT tag. VIF DIRECT consumes the remaining quadwords. */
static inline void tkFinishPacket(void *packet, void *end)
{
    TkDmaTag *tag = packet;
    u32 count = ((u32)((u8 *)end - (u8 *)tag) + 15) / 16 - 1;

    u32 direct = 0x50000000;
    tag->control = 0x10;
    tag->mark = 0;
    tag->qwc = count;
    tag->address = 0;
    tag->vifNop = 0;
    tag->vifDirect = direct | count;
}

#endif
