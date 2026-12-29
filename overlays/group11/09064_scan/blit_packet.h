#ifndef FFX_SCAN_PACKET_H
#define FFX_SCAN_PACKET_H

#include "common.h"
#include "ffx/types_core.h"

/* The ordering table reserves the first quadword. Direct transfers fill
 * it with a DMA END tag for the following 19 quadwords. */
typedef struct ScanBlitPacket {
    union {
        u_long128 q;
        u32 words[4];
    } dma;
    u64 setupTag[2];             /* 0x10 eight GS register writes in A+D mode */
    u64 test[2];                 /* 0x20 */
    u64 texa[2];
    u64 clamp[2];
    u64 tex0[2];
    u64 frame[2];
    u64 tex1[2];
    u64 alpha[2];
    u64 xyOffset[2];
    u64 spriteTag[2];            /* 0xA0 ST, RGBAQ, XYZ2, ST, XYZ2 */
    float s0, t0, q0;           /* 0xB0 */
    u32 padBC;
    u32 r, g, b, a;
    u32 x0, y0, z0, padDC;
    float s1, t1, q1;
    u32 padEC;
    u32 x1, y1, z1, padFC;
    u64 restoreTag[2];           /* 0x100 three entries from g_GsEnvInitPacket */
    u_long128 restore[3];
} ScanBlitPacket;

extern ScanBlitPacket g_blur_packets[];

void scan_dma_blend_fb_offset(ScanBlitPacket *, float, float, float, float, float, float, float, float, float);
void scan_dma_draw_tint_rect(ScanBlitPacket *, u32, u32, u32, u32, float, float, float, float);
void scan_dma_capture_fb_half(ScanBlitPacket *);
void scan_dma_blend_half_to_fb(ScanBlitPacket *, float, float, float, float, float);

#if defined(__R5900__)
typedef char ScanBlitPacketLayout[
    sizeof(ScanBlitPacket) == 0x140 &&
    offsetof(ScanBlitPacket, setupTag) == 0x10 &&
    offsetof(ScanBlitPacket, spriteTag) == 0xA0 &&
    offsetof(ScanBlitPacket, s0) == 0xB0 &&
    offsetof(ScanBlitPacket, x1) == 0xF0 &&
    offsetof(ScanBlitPacket, restore) == 0x110 ? 1 : -1];
#endif

#endif
