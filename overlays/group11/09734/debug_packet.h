#ifndef OVL_09734_DEBUG_PACKET_H
#define OVL_09734_DEBUG_PACKET_H

#include "debug_gif_packet.h"

extern u64 g_GsEnvInitPacket[];
extern int D_01B00BE8;
extern DbgPkt *g_debug_line_pkts[2];

extern void effect_gif_dma_send_scratchpad(void *);

#endif
