/* Task removal and packet emission in tu_327. */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_env.h"
#include "vu0.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_sif_ext.h"


void op_func_ot_free(u32 id, s32 bank)
{
    s8 *list;
    int i;

    if (id < OP_TIMED_CAPACITY) {
        int idx = id + bank;

        g_OpTimedCallbacks[idx].fn = 0;
        list = &g_OpTimedActiveIds[bank];
        for (i = 0; i < OP_TIMED_BANK_SIZE; i++) {
            if (list[i] == (s32)id) {
                goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        return;
    found:
        /* The original copies one byte past this bank before replacing the tail with -1. */
        for (; i < OP_TIMED_BANK_SIZE; i++) {
            list[i] = list[i + 1];
        }
        list[i - 1] = -1;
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

#define MAKE_XYZ2_7000(dst) do { \
    u_long128 _q; \
    __asm__ volatile("ori %0, $0, 0xFFFF\n\t" \
                     "dsll %0, %0, 16\n\t" \
                     "ori %0, %0, 0xFFFE\n\t" \
                     "pcpyld %0, %0, $0\n\t" \
                     "addiu %0, $0, 0x7000\n\t" \
                     "dsll32 %0, %0, 0\n\t" \
                     "ori %0, %0, 0x7000" : "=r"(_q)); \
    (dst) = _q; \
} while (0)

#define MAKE_XYZ2_9000(dst) { \
    u_long128 _q; \
    __asm__ volatile("ori %0, $0, 0xFFFF\n\t" \
                     "dsll %0, %0, 16\n\t" \
                     "ori %0, %0, 0xFFFE\n\t" \
                     "pcpyld %0, %0, $0\n\t" \
                     "ori %0, $0, 0x9000\n\t" \
                     "dsll32 %0, %0, 0\n\t" \
                     "ori %0, %0, 0x9000" : "=r"(_q)); \
    (dst) = _q; \
}

void *op_flash_ot(u8 *p, u32 col, u8 a2, u8 a3)
{
    u_long128 qcol;
    u64 t10 = 0x40A3400000008001ULL;
    register u64 t18 __asm__("$2") = 0x441EULL;
    u_long128 v0, v1;

    *(u64 *)(p + 0x10) = t10;
    *(u64 *)(p + 0x18) = t18;
    MMI_SQ_ZERO(0x20, p);
    p[0x20] = a2;
    p[0x24] = a3;
    *(u64 *)(p + 0x28) = 0x42ULL;
    __asm__ volatile("pextlb   %0, $0, %1\n"
                     "pextlh   %0, $0, %0"
                     : "=r"(qcol)
                     : "r"(col));
    *(u_long128 *)(p + 0x30) = qcol;
    MAKE_XYZ2_7000(v0);
    MAKE_XYZ2_9000(v1);
    *(u_long128 *)(p + 0x40) = v0;
    *(u_long128 *)(p + 0x50) = v1;
    ((void (*)(void *, s32, s32, s32))op_packet_add_ot_after_ppp)(p, 6, 0x17, 0);
    return p + 0x60;
}

void op_flash_path3(s32 col, s32 a1, s32 a2)
{
    register u32 b2 __asm__("$18") = a2 & 0xFF;
    register u32 b1 __asm__("$17") = a1 & 0xFF;
    u8 *p;
    u_long128 v0, v1;
    GsEnvPacket *gs;

    p = (u8 *)op_spr_alloc(0x100);
    gs = &g_GsEnvInitPacket;
    *(u64 *)(p + 0x00) = 0x70000007ULL;
    *(u64 *)(p + 0x10) = 0x60A3400000008001ULL;
    *(u64 *)(p + 0x18) = 0xE441EEULL;
    MMI_SQ_ZERO(0x20, p);
    *(u64 *)(p + 0x28) = 0x42ULL;
    *(u64 *)(p + 0x30) = 0x3000DULL;
    *(u64 *)(p + 0x38) = 0x47ULL;
    p[0x20] = b1;
    p[0x24] = b2;
    __asm__ volatile("pextlb %0, $0, %1" : "=r"(col) : "r"(col));
    __asm__ volatile("pextlh %0, $0, %1" : "=r"(col) : "r"(col));
    __asm__ volatile("sq %0, 0x40(%1)" : : "r"(col), "r"(p) : "memory");
    MAKE_XYZ2_7000(v0);
    MAKE_XYZ2_9000(v1);
    *(u_long128 *)(p + 0x50) = v0;
    *(u_long128 *)(p + 0x60) = v1;
    *(u_long128 *)(p + 0x70) = gs->test.quad;
    func_002DA610(0, 0);
    sceDmaSend(g_OpDmaGif, DMA_SCRATCHPAD_CHAIN(p));
    func_002DA610(0, 0);
    op_spr_free(0x100);
}

void op_flash_path3_forced(int a, u8 b, u8 c)
{
    op_gs1_transfer();
    op_flash_path3(a, b, c);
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
    __asm__ volatile("pextlb   %0, $0, %1\n"
                     "pextlh   %0, $0, %0"
                     : "=r"(col)
                     : "r"(c));
    pkt.rgbaq = col;
    pkt.gif2_hi = 0xEEEEEEEEEEULL;
    __asm__("");
    pkt.gif2_lo = 0x5000000000008001ULL;
    pkt.gs2 = gs->frame.quad;
    pkt.gs6 = gs->test.quad;
    pkt.gs7 = gs->tex1.quad;
    pkt.gs5 = gs->scissor.quad;
    pkt.gs8 = gs->texa.quad;
    pkt.dma_tag = 0x70000016ULL;
    pkt.dma_pad = 0ULL;
    func_002DA610(0, 0);
    FlushCache(0);
    sceDmaSend(g_OpDmaGif, &pkt);
    func_002DA610(0, 0);
}
