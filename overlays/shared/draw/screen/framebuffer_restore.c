#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_image.h"
#include "ffx/gs_psm.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_values.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/overdrive/overdrive_gs_globals.h"

extern void *g_framebuffer_save_buf;

extern int sceGsSetDefLoadImage(GsLoadImage *, short, short, short, short, short, short, short);
extern int sceGsExecLoadImage(GsLoadImage *, void *);

/* The saved picture: 512 x 416 points of 16 bits in the memory of the GS. */
#define SAVED_BASE 0x1A00
#define SAVED_WIDTH64 8                     /* in units of 64 points */
#define SAVED_FORMAT SCE_GS_PSMCT16S

/* The screen around the centre of the GS plane (2048, 2048), in sixteenths, half a point to the left and up. */
#define SCREEN_X(x) ((2048 - 256 + (x)) * 16 - 8)
#define SCREEN_Y(y) ((2048 - 208 + (y)) * 16 - 8)

/* Packets in the scratchpad as in gs_packet.h, whose type Qword differs from the one that gs_image.h brings.
 * Plain blocks: do { } while (0) gives another order of instructions. */
#define PACKET_DMA ((void *)0xF0000000U)    /* the scratchpad for the DMA controller */

#define PACKET_BEGIN(p, size, tag, registers) \
    { \
        (p) = (Qword *)0x70000000; \
        (p)->ul128 = 0; \
        (p)->ui32[0] = 0x70000000 | ((size) + 1); \
        (p)++; \
        (p)->ul128 = 0; \
        (p)->ul64[0] = (tag); \
        (p)->ul64[1] = (registers); \
        (p)++; \
    }

#define PACKET_ADD(p, value, address) \
    { \
        (p)->ul64[0] = (value); \
        (p)->ul64[1] = (address); \
        (p)++; \
    }

#define PACKET_UV(p, u, v) \
    { \
        (p)->ui32[0] = (u) * 16; \
        (p)->ui32[1] = (v) * 16; \
        (p)++; \
    }

#define PACKET_CORNER(p, x, y) \
    { \
        (p)->ui32[0] = SCREEN_X(x); \
        (p)->ui32[1] = SCREEN_Y(y); \
        (p)->ui32[2] = 0; \
        (p)->ui32[3] = 0; \
        (p)++; \
    }

#define PACKET_SEND(channel) \
    { \
        sceDmaSend(channel, PACKET_DMA); \
        sceGsSyncPath(0, 0); \
    }

/* Loads the saved picture into the memory of the GS and draws it over the whole screen. */
void effect_framebuffer_restore(void) {
    GsLoadImage img;
    DmaChannel *ch;
    Qword *p;

    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(&img, SAVED_BASE, SAVED_WIDTH64, SAVED_FORMAT, 0, 0, 512, 416);
    FlushCache(0);
    sceGsExecLoadImage(&img, g_framebuffer_save_buf);
    sceGsSyncPath(0, 0);

    ch = sceDmaGetChan(2);

    PACKET_BEGIN(p, 1, SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1), 0xE); /* address and data */
    PACKET_ADD(p, 0, GS_REG_TEXFLUSH);
    PACKET_SEND(ch);

    PACKET_BEGIN(p, 4, SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1), 0xE);
    PACKET_ADD(p, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);
    PACKET_ADD(p, SCE_GS_SET_CLAMP(2, 2, 0, 511, 0, 415), GS_REG_CLAMP_1);
    PACKET_ADD(p, SCE_GS_SET_TEX0(SAVED_BASE, SAVED_WIDTH64, SAVED_FORMAT, 9, 9, 1, 0, 0, 0, 0, 0, 0), GS_REG_TEX0_1);
    PACKET_ADD(p, 0x80 | (1 << 15) | (0x80UL << 32), GS_REG_TEXA); /* alpha 0x80, but 0 for black */
    PACKET_SEND(ch);

    /* A sprite with its texture: colour, two times texture point and corner, one register. */
    PACKET_BEGIN(p, 6, SCE_GIF_SET_TAG(1, 1, 1, 6 | 0x10 | 0x100, 0, 6), 0xE53531);
    p->ui32[0] = 0x80;
    p->ui32[1] = 0x80;
    p->ui32[2] = 0x80;
    p->ui32[3] = 0x80;
    p++;
    PACKET_UV(p, 0, 0);
    PACKET_CORNER(p, 0, 0);
    PACKET_UV(p, 512, 416);
    PACKET_CORNER(p, 512, 416);
    PACKET_ADD(p, g_GsEnvInitPacket[12], GS_REG_TEST_1);
    PACKET_SEND(ch);
}
