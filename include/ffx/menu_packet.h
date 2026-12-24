#ifndef FFX_MENU_PACKET_H
#define FFX_MENU_PACKET_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_values.h"

/* Register lists of the menu: the primitive, then the corners. */
#define MENU_REGS_LINE \
    (GIF_REGS4(GIF_REG_PRIM, GIF_REG_RGBAQ, GIF_REG_XYZ2, GIF_REG_RGBAQ) | (GIF_REGS2(GIF_REG_XYZ2, GIF_REG_NOP) << 16))
#define MENU_REGS_SPRITE \
    (GIF_REGS4(GIF_REG_PRIM, GIF_REG_UV, GIF_REG_XYZ2, GIF_REG_UV) | (GIF_REGS2(GIF_REG_XYZ2, GIF_REG_NOP) << 16))
#define MENU_REGS_TRIANGLE \
    (GIF_REGS4(GIF_REG_PRIM, GIF_REG_RGBAQ, GIF_REG_XYZ2, GIF_REG_RGBAQ) | \
     (GIF_REGS4(GIF_REG_XYZ2, GIF_REG_RGBAQ, GIF_REG_XYZ2, GIF_REG_NOP) << 16))
/* Four corners, each with a color. */
#define MENU_REGS_QUAD \
    (GIF_REGS4(GIF_REG_PRIM, GIF_REG_RGBAQ, GIF_REG_XYZ2, GIF_REG_RGBAQ) | \
     (GIF_REGS4(GIF_REG_XYZ2, GIF_REG_RGBAQ, GIF_REG_XYZ2, GIF_REG_RGBAQ) << 16) | (GIF_REGS2(GIF_REG_XYZ2, GIF_REG_NOP) << 32))
/* Two edges, each with a color. */
#define MENU_REGS_BOX \
    (GIF_REGS4(GIF_REG_PRIM, GIF_REG_RGBAQ, GIF_REG_XYZ2, GIF_REG_XYZ2) | \
     (GIF_REGS4(GIF_REG_RGBAQ, GIF_REG_XYZ2, GIF_REG_XYZ2, GIF_REG_NOP) << 16))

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

/* Texture filter (TEX1), then the texture (TEX0) and the colour (RGBAQ) of the next primitive. */
static inline GsAdPacket *tkPutTex0(GsAdPacket *cur, u64 tex, u32 color)
{
    cur[0].data = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
    cur[0].reg = GIF_REG_AD;
    cur[1].data = SCE_GS_SET_TEX1(1, 0, 0, 0, 0, 0, 0);
    cur[1].reg = GS_REG_TEX1_1;
    cur += 2;
    cur[0].data = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 2);
    cur[0].reg = GIF_REGS2(GIF_REG_TEX0_1, GIF_REG_RGBAQ);
    cur[1].data = tex;
    cur[1].reg = color;
    cur += 2;
    return cur;
}

#endif
