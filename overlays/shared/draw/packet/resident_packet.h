#ifndef FFX_RESIDENT_PACKET_H
#define FFX_RESIDENT_PACKET_H

#include "ffx/dma_channel.h"
#include "ffx/gs_prim.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_values.h"
#include "ffx/types.h"
#include "shared/battle/resident_api.h"

/* The screen around the centre of the GS plane (2048, 2048), in sixteenths, half a point to the left and up. */
#define SCREEN_X(x) ((2048 - 256 + (x)) * 16 - 8)
#define SCREEN_Y(y) ((2048 - 208 + (y)) * 16 - 8)

/* Packets in the scratchpad as in gs_packet.h, whose type Qword differs from the one that gs_image.h brings.
 * Plain blocks: do { } while (0) gives another order of instructions. */
#define PACKET_DMA ((void *)0xF0000000U)    /* the scratchpad for the DMA controller */

/* The DMA tag for `count` quadwords. */
#define PACKET_DMA_TAG(p, count) \
    { \
        (p)->ul128 = 0; \
        (p)->ui32[0] = 0x70000000 | (count); \
        (p)++; \
    }

#define PACKET_GIF_TAG(p, tag, registers) \
    { \
        (p)->ul128 = 0; \
        (p)->ul64[0] = (tag); \
        (p)->ul64[1] = (registers); \
        (p)++; \
    }

#define PACKET_BEGIN(p, size, tag, registers) \
    { \
        (p) = (Qword *)0x70000000; \
        PACKET_DMA_TAG(p, (size) + 1) \
        PACKET_GIF_TAG(p, tag, registers) \
    }

#define PACKET_QUAD(p, x, y, z, w) \
    { \
        (p)->ui32[0] = (x); \
        (p)->ui32[1] = (y); \
        (p)->ui32[2] = (z); \
        (p)->ui32[3] = (w); \
        (p)++; \
    }

#define PACKET_COLOR(p, r, g, b, a) PACKET_QUAD(p, r, g, b, a)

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

#define PACKET_CORNER(p, x, y) PACKET_QUAD(p, SCREEN_X(x), SCREEN_Y(y), 0, 0)

#define PACKET_SEND(channel) \
    { \
        sceDmaSend(channel, PACKET_DMA); \
        sceGsSyncPath(0, 0); \
    }

/* Copies the 512 x 416 points of a frame buffer to 0x1A00 as a texture of 16 bits, then restores the frame registers.
 * 12 quadwords with the GIF tag, which lists TEX0_1 itself; the other settings are pairs of value and register. */
#define PACKET_COPY_SCREEN(p, field, environment) \
    { \
        s32 _base; \
        PACKET_GIF_TAG(p, SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_SPRITE | GS_PRIM_TEXTURED | GS_PRIM_UV, 0, 11), 0x0EEE535136EEULL) \
        PACKET_ADD(p, SCE_GS_SET_FRAME(0xD0, 8, SCE_GS_PSMCT16S, 0), GS_REG_FRAME_1) \
        PACKET_ADD(p, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1) \
        if ((field) & 1) { \
            _base = 0; \
        } else { \
            _base = 0xD00; \
        } \
        (p)->ul64[0] = (u64)(_base | (8 << 14) | (9 << 26)) | ((u64)9 << 30); \
        (p)++; \
        PACKET_UV(p, 0, 0) \
        PACKET_COLOR(p, 0x80, 0x80, 0x80, 0x80) \
        PACKET_CORNER(p, 0, 0) \
        PACKET_UV(p, 512, 416) \
        PACKET_CORNER(p, 512, 416) \
        PACKET_ADD(p, 0, GS_REG_TEXFLUSH) \
        PACKET_ADD(p, (environment)[GS_ENV_FRAME], GS_REG_FRAME_1) \
        PACKET_ADD(p, (environment)[GS_ENV_TEST], GS_REG_TEST_1) \
    }

#endif
