/* tu_348 0x2dba00-0x2dc110: medium; libdma (config/tu_map.tsv) */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/field_particle.h"

/* DEBT(CAST) */
s32 sceDmaPutStallAddr(s32 arg0) {
    s32 p;
    s32 old;
    s32 m1;

    p = 0x10000000;
    m1 = 0xFFFF0000;
    /* DEBT(ORDER): Form both upper halves before applying the low immediates. */
    __asm__("" : "+r"(p), "+r"(m1));
    p |= 0xE060;
    m1 |= 0xFFFF;
    old = *(s32 *)p;
    if (arg0 != m1) {
        *(s32 *)0x1000E060 = arg0;
    }
    return old;
}

static inline int dmaActive(const DmaControl *control)
{
    return control->bits.start;
}

static inline void dmaStopOnTimeout(DmaChannel *channel)
{
    DmaControl updated;
    DmaControl current;

    printf(g_SceDmaSyncTimeoutMsg);
    current.word = channel->chcr.word;
    if (dmaActive(&current)) {
        do {
            updated = current;
            updated.bits.start = 0;
            current = updated;
        } while (dmaActive(&current));
        channel->chcr.word = current.word;
    }
}

static inline void dmaWait(DmaChannel *channel)
{
    int timeout = 0x1000000;

    while (channel->chcr.word & 0x100) {
        timeout--;
        if (timeout < 0) {
            dmaStopOnTimeout(channel);
        }
    }
}

void sceDmaSend(DmaChannel *channel, const void *chain) {
    DmaControl control;

    dmaWait(channel);
    if (channel->tadr != 0xffffffffU) {
        channel->tadr = (u32)chain;
    }
    control.word = channel->chcr.word;
    channel->qwc = 0;
    control.bits.mode = 1;
    control.bits.direction = 1;
    control.bits.start = 1;
    channel->chcr.word = control.word;
}

void sceDmaSendN(DmaChannel *channel, const void *data, int count) {
    DmaControl control;

    dmaWait(channel);
    if (channel->madr != 0xffffffffU) {
        channel->madr = (u32)data;
    }
    control.word = channel->chcr.word;
    channel->qwc = count;
    control.bits.mode = 0;
    control.bits.direction = 1;
    control.bits.start = 1;
    channel->chcr.word = control.word;
}

void sceDmaSendI(void *address, int memory, int count) {
    DmaChannel *channel = address;
    DmaControl control;

    dmaWait(channel);
    if (channel->madr != 0xffffffffU) {
        channel->madr = memory;
    }
    control.word = channel->chcr.word;
    channel->qwc = count;
    control.bits.mode = 2;
    control.bits.direction = 1;
    control.bits.start = 1;
    channel->chcr.word = control.word;
}

void sceDmaRecv(void *address) {
    DmaChannel *channel = address;
    DmaControl control;

    dmaWait(channel);
    control.word = channel->chcr.word;
    channel->qwc = 0;
    control.bits.mode = 1;
    control.bits.direction = 0;
    control.bits.start = 1;
    channel->chcr.word = control.word;
}

void sceDmaRecvN(DmaChannel *channel, void *data, int count) {
    DmaControl control;

    dmaWait(channel);
    if (channel->madr != 0xffffffffU) {
        channel->madr = (u32)data;
    }
    control.word = channel->chcr.word;
    channel->qwc = count;
    control.bits.mode = 0;
    control.bits.direction = 0;
    control.bits.start = 1;
    channel->chcr.word = control.word;
}

void sceDmaRecvI(void *address, int memory, int count) {
    DmaChannel *channel = address;
    DmaControl control;

    dmaWait(channel);
    if (channel->madr != 0xffffffffU) {
        channel->madr = memory;
    }
    control.word = channel->chcr.word;
    channel->qwc = count;
    control.bits.mode = 2;
    control.bits.direction = 0;
    control.bits.start = 1;
    channel->chcr.word = control.word;
}

#ifdef FFX_TARGET_JP
/* These early libdma entry points only report that the service is missing. */
extern char g_SceDmaSendMMsg[];

void sceDmaSendM(void)
{
    printf(g_SceDmaSendMMsg);
}
#endif

int sceDmaSync(DmaChannel *channel, int mode, int timeout) {
    if (mode == 1) {
        return (channel->chcr.word >> 8) & 1;
    }
    if (timeout == 0) {
        timeout = 0x1000000;
    }
    while (channel->chcr.word & 0x100) {
        timeout--;
        if (timeout < 0) {
            dmaStopOnTimeout(channel);
        }
    }
    return 0;
}

int sceDmaWatch(void *address, unsigned int end, int mode, int timeout) {
    DmaChannel *channel = address;

    if (mode == 1) {
        return channel->madr < end;
    }
    if (timeout == 0) {
        timeout = 0x1000000;
    }
    while (channel->madr < end) {
        timeout--;
        if (timeout < 0) {
            dmaStopOnTimeout(channel);
        }
    }
    return 0;
}

#ifdef FFX_TARGET_JP
extern char g_SceDmaSyncNMsg[];
extern char g_SceDmaLastSyncTimeMsg[];

int sceDmaSyncN(void)
{
    printf(g_SceDmaSyncNMsg);
    return 0;
}

void sceDmaLastSyncTime(void)
{
    printf(g_SceDmaLastSyncTimeMsg);
}
#endif
