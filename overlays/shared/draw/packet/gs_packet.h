#ifndef FFX_GS_PACKET_H
#define FFX_GS_PACKET_H

/* A list of GS registers, built in the scratchpad and sent to the GIF. */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_values.h"
#include "qword.h"
#include "shared/battle/resident_api.h"

typedef unsigned long u64;

#define GS_PACKET ((Qword *)0x70000000)         /* the scratchpad */
#define GS_PACKET_DMA ((void *)0xF0000000U)     /* the same address for the DMA controller */

/* These are plain blocks: with do { } while (0) the compiler schedules the stores in another order.
 * The DMA tag and the GIF tag for `count` registers; `p` is then the place of the first one. */
#define GS_PACKET_BEGIN(p, count) \
    { \
        (p) = GS_PACKET; \
        (p)->q = 0; \
        (p)->w[0] = 0x70000000 | ((count) + 1); \
        (p)++; \
        (p)->q = 0; \
        (p)->d[0] = SCE_GIF_SET_TAG(count, 1, 0, 0, 0, 1); \
        (p)->d[1] = 0xE; /* address and data */ \
        (p)++; \
    }

#define GS_PACKET_ADD(p, value, address) \
    { \
        (p)->d[0] = (value); \
        (p)->d[1] = (address); \
        (p)++; \
    }

#define GS_PACKET_SEND(channel) \
    { \
        sceDmaSend(channel, GS_PACKET_DMA); \
        sceGsSyncPath(0, 0); \
    }

#endif
