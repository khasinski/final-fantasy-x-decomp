#ifndef FFX_IOPSOUND_REVERB_H
#define FFX_IOPSOUND_REVERB_H

#include "iopsound.h"

/* Sequence startup can run immediately or after DMA clears the reverb
 * buffers. The second sound core runs the completion callback. */
typedef struct ReverbArgs {
    s32 clearReverb;
    s8 *header;
    s32 waveAddress;
    s32 sequenceId;
    s32 startOffset;
} ReverbArgs;

typedef s32 (*ReverbCallback)(s32 channel, ReverbArgs *args);

typedef struct {
    ReverbCallback callback;
    s32 unk04;
    ReverbArgs args;   /* 0x08 */
    s32 unk1C;
    s32 ptr0;          /* 0x20 */
    s32 rem0;
    s32 ptr1;
    s32 rem1;
} ReverbDmaState;

extern ReverbDmaState D_06D270;
s32 func_008214(s32 channel, ReverbArgs *args);
s32 func_0086F8(s32 channel);

s32 func_00FC2C(s32 channel, s32 mode, void *src, u32 addr, u32 size);
s32 func_00FDF4(s32 channel, void *handler, void *arg);

#endif
