/* Second part of the drawing code of op_2B1E08.c. It removes callbacks from the four lists which op_ot_draw runs. It
 * also draws the screen flash, a rectangle in one color, either as a packet in the ordering table or directly by DMA
 * to the GS, and copies a frame buffer into a work buffer in VRAM, which a movie script command uses. */
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/menu_to_ext.h" /* SCE_GIF_SET_TAG */
#include "ffx/dma_channel.h"
#include "ffx/gs_env.h"
#include "vu0.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_sif_ext.h"
#include "op_vu0.h"


/* Removes the callback with number id from a bank and closes the gap in the list of active ones. */
void op_func_ot_free(u32 id, s32 bank)
{
    s8 *active;
    int i;

    if (id < OP_TIMED_CAPACITY) {
        int slot = id + bank;

        g_OpTimedCallbacks[slot].fn = 0;
        active = &g_OpTimedActiveIds[bank];
        for (i = 0; i < OP_TIMED_BANK_SIZE; i++) {
            if (active[i] == (s32)id) {
                goto found; /* DEBT(GOTO): a break makes gcc move the test to the end of the loop */
            }
        }
        return;
    found:
        /* The original copies one byte past this bank before replacing the tail with -1. */
        for (; i < OP_TIMED_BANK_SIZE; i++) {
            active[i] = active[i + 1];
        }
        active[i - 1] = -1;
    }
}

void op_func_before_ot_free(u32 id) {
    op_func_ot_free(id, OP_TIMED_BANK_0);
}

void op_func_after_ot3d_free(u32 id) {
    op_func_ot_free(id, OP_TIMED_BANK_1);
}

void op_func_before_wot_free(u32 id) {
    op_func_ot_free(id, OP_TIMED_BANK_2);
}

void op_func_final_free(u32 id) {
    op_func_ot_free(id, OP_TIMED_BANK_3);
}

/* ALPHA_1 write: the blend equation and the fixed alpha value are stored as single bytes. */
typedef struct OpAlphaBytes {
    u8 blend;
    u8 pad1[3];
    u8 fix;
    u8 pad5[3];
    u64 reg;
} OpAlphaBytes;

/* A blended rectangle over the whole screen, for an ordering table. */
typedef struct OpFlashPacket {
    /* 0x00 */ u64 dma[2]; /* OpChain10; no pointers here, the offsets are fixed */
    /* 0x10 */ struct { u64 tag, registers; } gif;
    /* 0x20 */ OpAlphaBytes alpha;
    /* 0x30 */ u_long128 rgba;
    /* 0x40 */ u_long128 xyz0;
    /* 0x50 */ u_long128 xyz1;
} OpFlashPacket;

/* The same sent at once: it switches the depth test off and restores TEST at the end. */
typedef struct OpFlashPath3Packet {
    /* 0x00 */ u64 dmaTag;
    /* 0x08 */ u64 dmaPad;
    /* 0x10 */ struct { u64 tag, registers; } gif;
    /* 0x20 */ OpAlphaBytes alpha;
    /* 0x30 */ GsAdPacket test;
    /* 0x40 */ u_long128 rgba;
    /* 0x50 */ u_long128 xyz0;
    /* 0x60 */ u_long128 xyz1;
    /* 0x70 */ u_long128 restoreTest;
} OpFlashPath3Packet;

/* PRIM of the flash: a sprite (6) with ABE and FST */
#define FLASH_PRIM 0x146

/* Colors the whole screen: writes the packet into buffer, adds it to the ordering table after the ppp callbacks and
 * returns the end of the packet. blend and fix are the two bytes of ALPHA_1. */
void *op_flash_ot(u8 *buffer, u32 color, u8 blend, u8 fix)
{
    OpFlashPacket *packet = (OpFlashPacket *)buffer;
    u_long128 rgba;
    u64 tag = SCE_GIF_SET_TAG(1, 1, 1, FLASH_PRIM, 0, 4);
    register u64 registers __asm__("$2") = 0x441EULL; /* A+D, RGBAQ, XYZF2, XYZF2; DEBT(REG): without the pin the two constants swap $2 and $3 */
    u_long128 corner0, corner1;

    packet->gif.tag = tag;
    packet->gif.registers = registers;
    MMI_SQ_ZERO(0x20, packet); /* alpha */
    packet->alpha.blend = blend;
    packet->alpha.fix = fix;
    packet->alpha.reg = GS_REG_ALPHA_1;
    MMI_EXPAND_U8X4(rgba, color);
    packet->rgba = rgba;
    OP_XYZ2_FAR_7000(corner0);
    OP_XYZ2_FAR_9000(corner1);
    packet->xyz0 = corner0;
    packet->xyz1 = corner1;
    op_packet_add_ot_after_ppp((OpChain10 *)packet->dma, sizeof(*packet) / sizeof(Qword), 0x17, 0);
    return packet + 1;
}

/* The packet of op_flash_path3. blend and fix are s16 because the bytes ask for it: with int parameters gcc gives op_flash_path3 other registers. */
static inline void opFlashFillPacket(OpFlashPath3Packet *packet, s32 color, s16 blend, s16 fix)
{
    GsEnvPacket *env = &g_GsEnvInitPacket;
    u_long128 corner0, corner1;

    packet->dmaTag = DMA_TAG_END(sizeof(*packet) / sizeof(Qword) - 1);
    packet->gif.tag = SCE_GIF_SET_TAG(1, 1, 1, FLASH_PRIM, 0, 6);
    packet->gif.registers = 0xE441EEULL; /* A+D, A+D, RGBAQ, XYZF2, XYZF2, A+D */
    MMI_SQ_ZERO(0x20, packet); /* alpha */
    packet->alpha.reg = GS_REG_ALPHA_1;
    packet->test.data = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1); /* alpha > 0, any depth */
    packet->test.reg = GS_REG_TEST_1;
    packet->alpha.blend = blend;
    packet->alpha.fix = fix;
    MMI_EXPAND_U8X4_SQ(packet, 0x40, color); /* rgba */
    OP_XYZ2_FAR_7000(corner0);
    OP_XYZ2_FAR_9000(corner1);
    packet->xyz0 = corner0;
    packet->xyz1 = corner1;
    packet->restoreTest = env->test.quad;
}

/* The same at once, over PATH3. */
void op_flash_path3(s32 color, s32 blend, s32 fix)
{
    u8 blendByte = blend;
    u8 fixByte = fix;
    OpFlashPath3Packet *packet = (OpFlashPath3Packet *)op_spr_alloc(0x100);

    opFlashFillPacket(packet, color, blendByte, fixByte);
    sceGsSyncPath(0, 0);
    sceDmaSend(g_OpDmaGif, DMA_SCRATCHPAD_CHAIN(packet));
    sceGsSyncPath(0, 0);
    op_spr_free(0x100);
}

/* Sets the GS registers of the frame first. */
void op_flash_path3_forced(int color, u8 blend, u8 fix)
{
    op_gs1_transfer();
    op_flash_path3(color, blend, fix);
}

void FlushCache(int);

typedef struct {
    u64 dma_tag;      /* 0x00 */
    u64 dma_pad;      /* 0x08 */
    u64 gif0_lo;      /* 0x10 */
    u64 gif0_hi;      /* 0x18 */
    u64 texflush;     /* 0x20 */
    u64 texflush_reg; /* 0x28 */
    u64 clamp;        /* 0x30 */
    u64 clamp_reg;    /* 0x38 */
    u64 test;         /* 0x40 */
    u64 test_reg;     /* 0x48 */
    u64 frame;        /* 0x50 */
    u64 frame_reg;    /* 0x58 */
    u64 tex0;         /* 0x60 */
    u64 tex0_reg;     /* 0x68 */
    u64 texa;         /* 0x70 */
    u64 texa_reg;     /* 0x78 */
    u32 alpha_lo;     /* 0x80 */
    u32 alpha_hi;     /* 0x84 */
    u32 alpha_reg;    /* 0x88 */
    u32 alpha_pad;    /* 0x8C */
    u64 tex1;         /* 0x90 */
    u64 tex1_reg;     /* 0x98 */
    u64 scissor;      /* 0xA0 */
    u64 scissor_reg;  /* 0xA8 */
    u64 gif1_lo;      /* 0xB0 */
    u64 gif1_hi;      /* 0xB8 */
    u32 st0_s;        /* 0xC0 */
    u32 st0_t;        /* 0xC4 */
    float st0_q;      /* 0xC8 */
    u32 st0_pad;      /* 0xCC */
    u_long128 rgbaq;  /* 0xD0 */
    u32 xyz0_x;       /* 0xE0 */
    u32 xyz0_y;       /* 0xE4 */
    u32 xyz0_z;       /* 0xE8 */
    u32 xyz0_f;       /* 0xEC */
    float st1_s;      /* 0xF0 */
    float st1_t;      /* 0xF4 */
    float st1_q;      /* 0xF8 */
    u32 st1_pad;      /* 0xFC */
    u32 xyz1_x;       /* 0x100 */
    u32 xyz1_y;       /* 0x104 */
    u32 xyz1_z;       /* 0x108 */
    u32 xyz1_f;       /* 0x10C */
    u64 gif2_lo;      /* 0x110 */
    u64 gif2_hi;      /* 0x118 */
    u_long128 gs6;    /* 0x120 */
    u_long128 gs2;    /* 0x130 */
    u_long128 gs7;    /* 0x140 */
    u_long128 gs5;    /* 0x150 */
    u_long128 gs8;    /* 0x160 */
} Pkt2B3168;

void op_frame_draw_acc_path3(int arg0)
{
    Pkt2B3168 pkt;
    GsEnvPacket *gs;
    u16 fbp;
    u_long128 col;
    u32 c;

    op_gs1_transfer();
    gs = &g_GsEnvInitPacket;
    fbp = gs->frame.ad.data & 0x1FF;
    if (arg0 == 0) {
        if (fbp != 0) {
            fbp = 0xD00;
        }
    } else {
        if (fbp == 0) {
            fbp = 0xD00;
        } else {
            fbp = 0;
        }
    }
    pkt.gif0_lo = 0x9000000000000001ULL;
    pkt.gif0_hi = 0xEEEEEEEEEEULL;
    pkt.texflush = 0ULL;
    pkt.texflush_reg = 0x3FULL;
    pkt.clamp = 0x5ULL;
    pkt.clamp_reg = 0x8ULL;
    pkt.test = 0x30003ULL;
    pkt.test_reg = 0x47ULL;
    pkt.frame = 0x00010A0800D0ULL;
    pkt.frame_reg = 0x4CULL;
    pkt.tex0 = 0x000264120000ULL | fbp;
    pkt.tex0_reg = 0x6ULL;
    pkt.texa = 0x80ULL;
    pkt.texa_reg = 0x3BULL;
    pkt.alpha_lo = 0x44;
    pkt.alpha_hi = 0;
    pkt.alpha_reg = 0x42;
    pkt.tex1 = 0x1ULL;
    pkt.tex1_reg = 0x14ULL;
    pkt.scissor = 0x019F000001FF0000ULL;
    pkt.scissor_reg = 0x40ULL;
    pkt.gif1_lo = 0x502B400000000001ULL;
    pkt.gif1_hi = 0x42412ULL;
    pkt.st0_s = 0;
    pkt.st0_t = 0;
    pkt.st0_q = 1.0f;
    pkt.st1_s = 1.0f;
    pkt.st1_t = 0.8125f;
    pkt.st1_q = 1.0f;
    pkt.xyz0_x = 0x7000;
    pkt.xyz0_y = 0x7300;
    pkt.xyz0_z = 1;
    pkt.xyz0_f = 0;
    pkt.xyz1_x = 0x9000;
    pkt.xyz1_y = 0x8D00;
    pkt.xyz1_z = 1;
    pkt.xyz1_f = 0;
    c = 0x80808080;
    MMI_EXPAND_U8X4(col, c);
    pkt.rgbaq = col;
    pkt.gif2_hi = 0xEEEEEEEEEEULL;
    __asm__(""); /* DEBT(ORDER): without it other registers hold the constants of the packet */
    pkt.gif2_lo = 0x5000000000008001ULL;
    pkt.gs2 = gs->frame.quad;
    pkt.gs6 = gs->test.quad;
    pkt.gs7 = gs->tex1.quad;
    pkt.gs5 = gs->scissor.quad;
    pkt.gs8 = gs->texa.quad;
    pkt.dma_tag = 0x70000016ULL;
    pkt.dma_pad = 0ULL;
    sceGsSyncPath(0, 0);
    FlushCache(0);
    sceDmaSend(g_OpDmaGif, &pkt);
    sceGsSyncPath(0, 0);
}
