#ifndef OVL_09142_LINE_PACKET_H
#define OVL_09142_LINE_PACKET_H

#include "shared/debug/debug_line_packet.h"

static __inline__ void emitLine(u32 x0, u32 y0, u32 z0, u32 x1, u32 y1, u32 z1, u64 rgba)
{
    DebugLinePacket *pkt;
    const GsEnvPacket *env = &g_GsEnvInitPacket;
    int *activeBuffer = &g_debug_line_pkt_index;

    *activeBuffer ^= 1;
    pkt = g_debug_line_pkts[*activeBuffer];
    pkt->dmaTag = (u_long128)0x70000008ULL;
    pkt->setup.tag = SCE_GIF_SET_TAG(2, 0, 0, 0, 0, 1);
    pkt->setup.registers = 0xEULL;
    pkt->color.value = rgba;
    pkt->color.address = GS_REG_RGBAQ;
    pkt->zbuf.value = SCE_GS_SET_ZBUF(0x108, SCE_GS_PSMZ24, 0);
    pkt->zbuf.address = GS_REG_ZBUF_1;
    pkt->line.tag = SCE_GIF_SET_TAG(1, 0, 1, 1, 0, 2);
    pkt->line.registers = 0x55ULL;
    pkt->from.x = x0;
    pkt->from.y = y0;
    pkt->from.z = z0;
    pkt->from.w = 0;
    pkt->to.x = x1;
    pkt->to.y = y1;
    pkt->to.z = z1;
    pkt->to.w = 0;
    pkt->restore.tag = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1);
    pkt->restore.registers = 0xEULL;
    pkt->sceneZbuf.value = gsEnvData(&env->zbuf);
    pkt->sceneZbuf.address = gsEnvRegister(&env->zbuf);
    effect_gif_dma_send_scratchpad(pkt);
}

#endif
