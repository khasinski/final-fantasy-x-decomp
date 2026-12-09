#ifndef FFX_DEBUG_GIF_PACKET_H
#define FFX_DEBUG_GIF_PACKET_H

#include "common.h"

typedef unsigned long u64;

typedef struct DbgPkt {
    u_long128 dma;
    u64 q10;
    u64 q18;
    u64 q20;
    u64 q28;
    u64 q30;
    u64 q38;
    u64 q40;
    u64 q48;
    u32 w50;
    u32 w54;
    u32 w58;
    u32 w5c;
    u32 w60;
    u32 w64;
    u32 w68;
    u32 w6c;
    u64 q70;
    u64 q78;
    u64 q80;
    u64 q88;
} DbgPkt;

#endif
