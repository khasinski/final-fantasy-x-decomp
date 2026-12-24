#ifndef OVL_09142_LINE_PACKET_H
#define OVL_09142_LINE_PACKET_H

#include "ffx/gs_regs.h"
#include "debug_gif_packet.h"

extern int g_debug_line_pkt_index;
extern DbgPkt *g_debug_line_pkts[2];
extern u64 g_GsEnvInitPacket[];
void effect_gif_dma_send_scratchpad(void *);

static __inline__ void emitLine(u32 x0, u32 y0, u32 z0, u32 x1, u32 y1, u32 z1, u64 rgba)
{
    DbgPkt *pkt;
    int *activeBuffer = &g_debug_line_pkt_index;

    *activeBuffer ^= 1;
    pkt = g_debug_line_pkts[*activeBuffer];
    pkt->dma = (u_long128)0x70000008ULL;
    pkt->q10 = 0x1000000000000002ULL;
    pkt->q18 = 0xEULL;
    pkt->q20 = rgba;
    pkt->q28 = 0x1ULL;
    pkt->q30 = 0x31000108ULL;
    pkt->q38 = GS_REG_ZBUF_1;
    pkt->q40 = 0x2000C00000000001ULL;
    pkt->q48 = 0x55ULL;
    pkt->w50 = x0;
    pkt->w54 = y0;
    pkt->w58 = z0;
    pkt->w5c = 0;
    pkt->w60 = x1;
    pkt->w64 = y1;
    pkt->w68 = z1;
    pkt->w6c = 0;
    pkt->q70 = 0x1000000000008001ULL;
    pkt->q78 = 0xEULL;
    pkt->q80 = g_GsEnvInitPacket[6];
    pkt->q88 = g_GsEnvInitPacket[7];
    effect_gif_dma_send_scratchpad(pkt);
}

#endif
