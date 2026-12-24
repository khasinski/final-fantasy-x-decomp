#ifndef FFX_DEBUG_LINE_PACKET_H
#define FFX_DEBUG_LINE_PACKET_H

/* The packet of the debug lines: colour and Z buffer without write mask, the line, and the Z buffer of the scene again. */
#include "common.h"
#include "ffx/gs_env.h"
#include "ffx/gs_psm.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_values.h"

typedef struct {
    u64 tag, registers;
} DebugLineTag;

typedef struct {
    u64 value, address;
} DebugLineRegister;

typedef struct {
    u32 x, y, z, w;
} DebugLinePoint;

typedef struct DebugLinePacket {
    u_long128 dmaTag;
    DebugLineTag setup;         /* 0x10 */
    DebugLineRegister color;    /* 0x20 */
    DebugLineRegister zbuf;     /* 0x30 */
    DebugLineTag line;          /* 0x40 */
    DebugLinePoint from, to;    /* 0x50 */
    DebugLineTag restore;       /* 0x70 */
    DebugLineRegister sceneZbuf; /* 0x80 */
} DebugLinePacket;

extern int g_debug_line_pkt_index;
extern DebugLinePacket *g_debug_line_pkts[2];
extern void effect_gif_dma_send_scratchpad(void *);

#endif
